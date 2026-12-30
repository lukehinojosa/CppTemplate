#include "SystemVideo.h"

#include <algorithm>
#include <array>
#include <cstring>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <codecapi.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mftransform.h>
#include <strmif.h>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr int BLOCK = 16; // Video is made of squares this large
        constexpr DWORD LONGEST_WAIT = 2000; // Milliseconds
        constexpr LONGLONG SECOND = 10000000; // As Windows counts time in video

        // Lets go of what Windows lent
        template<typename T> class Held
        {
        public:
            Held() = default;
            ~Held() { reset(); }
            Held(const Held&) = delete;
            Held& operator=(const Held&) = delete;

            void reset()
            {
                if (mpThing != nullptr)
                {
                    mpThing->Release();
                    mpThing = nullptr;
                }
            }
            T* get() const { return mpThing; }
            T* operator->() const { return mpThing; }
            T** fill()
            {
                reset();
                return &mpThing;
            }
            void** fillAny() { return (void**)fill(); }

        private:
            T* mpThing = nullptr;
        };

        bool worked(HRESULT result)
        {
            return SUCCEEDED(result);
        }

        // Some editions of Windows don't have this, so the editor has to be able to start without it
        class Foundation
        {
        public:
            Foundation()
            {
                mLibrary = LoadLibraryExW(L"mfplat.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                const bool isFound = mLibrary != nullptr && find(pStartUp, "MFStartup") && find(pShutDown, "MFShutdown") && find(pList, "MFTEnumEx") &&
                                     find(pMakeType, "MFCreateMediaType") && find(pMakeSample, "MFCreateSample") && find(pMakeBuffer, "MFCreateMemoryBuffer");
                mIsThere = isFound && worked(pStartUp(MF_VERSION, MFSTARTUP_LITE));
            }
            ~Foundation()
            {
                if (mIsThere)
                {
                    (void)pShutDown(); // There's nothing to do about it
                }
                if (mLibrary != nullptr)
                {
                    FreeLibrary(mLibrary);
                }
            }
            Foundation(const Foundation&) = delete;
            Foundation& operator=(const Foundation&) = delete;

            [[nodiscard]] bool isThere() const { return mIsThere; }

            decltype(&MFStartup) pStartUp = nullptr;
            decltype(&MFShutdown) pShutDown = nullptr;
            decltype(&MFTEnumEx) pList = nullptr;
            decltype(&MFCreateMediaType) pMakeType = nullptr;
            decltype(&MFCreateSample) pMakeSample = nullptr;
            decltype(&MFCreateMemoryBuffer) pMakeBuffer = nullptr;

        private:
            template<typename T> [[nodiscard]] bool find(T& pFunction, const char* pName) const
            {
                pFunction = reinterpret_cast<T>(GetProcAddress(mLibrary, pName));
                return pFunction != nullptr;
            }

            HMODULE mLibrary = nullptr;
            bool mIsThere = false;
        };

        // Windows wants to know which threads use what it lends
        class ThreadEntry
        {
        public:
            ThreadEntry() : mIsIn(worked(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {}
            ~ThreadEntry()
            {
                if (mIsIn)
                {
                    CoUninitialize();
                }
            }
            ThreadEntry(const ThreadEntry&) = delete;
            ThreadEntry& operator=(const ThreadEntry&) = delete;

        private:
            bool mIsIn;
        };

        class WindowsCoder : public SystemCoder
        {
        public:
            explicit WindowsCoder(const engine::graphics::VideoShape& shape) : mShape(shape) {}
            ~WindowsCoder() override;

            [[nodiscard]] bool start(SystemVideo::Maker maker);
            [[nodiscard]] bool encode(const std::vector<std::uint8_t>& planes, bool& isWhole, std::vector<std::uint8_t>& bytes) override;

        private:
            [[nodiscard]] bool startOne(IMFActivate& activate);
            [[nodiscard]] bool describeOutput();
            [[nodiscard]] bool describeInput();
            [[nodiscard]] bool describeSize(IMFMediaType& type) const;
            void set(const GUID& what, ULONG value) const;
            void setFlag(const GUID& what, bool value) const;
            [[nodiscard]] bool waitFor(MediaEventType wanted);
            [[nodiscard]] bool give(const std::vector<std::uint8_t>& planes);
            [[nodiscard]] bool collect(bool& isWhole, std::vector<std::uint8_t>& bytes);
            [[nodiscard]] bool readSample(IMFSample& sample, bool& isWhole, std::vector<std::uint8_t>& bytes) const;
            void addHead(std::vector<std::uint8_t>& bytes) const;

            ThreadEntry mEntry; // First, so that it's the last to go
            Foundation mFoundation;
            engine::graphics::VideoShape mShape;
            Held<IMFTransform> mpCoder;
            Held<IMFMediaEventGenerator> mpEvents; // Only of those that work beside us
            Held<ICodecAPI> mpKnobs;
            MFT_OUTPUT_STREAM_INFO mOutput{};
            std::uint64_t mCount = 0;
            int mInputsWanted = 0; // Said before they were waited for
            int mOutputsReady = 0;
        };

        WindowsCoder::~WindowsCoder()
        {
            if (mpCoder.get() != nullptr)
            {
                (void)mpCoder->ProcessMessage(MFT_MESSAGE_COMMAND_FLUSH, 0); // It's let go of either way
                (void)mpCoder->ProcessMessage(MFT_MESSAGE_NOTIFY_END_STREAMING, 0);
            }
        }

        bool WindowsCoder::start(SystemVideo::Maker maker)
        {
            const MFT_REGISTER_TYPE_INFO from{ MFMediaType_Video, MFVideoFormat_NV12 };
            const MFT_REGISTER_TYPE_INFO to{ MFMediaType_Video, MFVideoFormat_H264 };
            if (!mFoundation.isThere())
            {
                return false;
            }
            const std::array<UINT32, 2> kinds = { MFT_ENUM_FLAG_HARDWARE | MFT_ENUM_FLAG_SORTANDFILTER, MFT_ENUM_FLAG_SYNCMFT | MFT_ENUM_FLAG_SORTANDFILTER };
            bool isStarted = false;
            for (std::size_t kind = maker == SystemVideo::Maker::PROGRAM ? 1 : 0; kind < kinds.size() && !isStarted; kind++)
            {
                IMFActivate** ppFound = nullptr;
                UINT32 count = 0;
                if (!worked(mFoundation.pList(MFT_CATEGORY_VIDEO_ENCODER, kinds[kind], &from, &to, &ppFound, &count)))
                {
                    continue;
                }
                CORE_ASSERT(count == 0 || ppFound != nullptr);
                for (UINT32 i = 0; i < count; i++)
                {
                    isStarted = isStarted || startOne(*ppFound[i]);
                    ppFound[i]->Release();
                }
                CoTaskMemFree((void*)ppFound);
            }
            CORE_ASSERT(!isStarted || mpCoder.get() != nullptr);
            return isStarted;
        }

        bool WindowsCoder::startOne(IMFActivate& activate)
        {
            Held<IMFAttributes> pAbout;
            UINT32 isBeside = FALSE;
            mpEvents.reset();
            mpKnobs.reset();
            if (!worked(activate.ActivateObject(IID_IMFTransform, mpCoder.fillAny())))
            {
                return false;
            }
            CORE_ASSERT(mpCoder.get() != nullptr);
            if (worked(mpCoder->GetAttributes(pAbout.fill())) && pAbout.get() != nullptr)
            {
                isBeside = MFGetAttributeUINT32(pAbout.get(), MF_TRANSFORM_ASYNC, FALSE);
                (void)pAbout->SetUINT32(MF_TRANSFORM_ASYNC_UNLOCK, TRUE); // Those that don't know it ignore it
                (void)pAbout->SetUINT32(MF_LOW_LATENCY, TRUE);
            }
            if (isBeside != FALSE && !worked(mpCoder->QueryInterface(IID_IMFMediaEventGenerator, mpEvents.fillAny())))
            {
                return false;
            }
            if (worked(mpCoder->QueryInterface(__uuidof(ICodecAPI), mpKnobs.fillAny())))
            {
                set(CODECAPI_AVEncCommonRateControlMode, eAVEncCommonRateControlMode_CBR);
                set(CODECAPI_AVEncCommonMeanBitRate, (ULONG)mShape.bitsPerSecond);
                set(CODECAPI_AVEncMPVDefaultBPictureCount, 0);
                set(CODECAPI_AVEncMPVGOPSize, 0xffffffff); // Whole ones only when asked for
                setFlag(CODECAPI_AVLowLatencyMode, true);
            }
            const bool isStarted = describeOutput() && describeInput() && worked(mpCoder->GetOutputStreamInfo(0, &mOutput)) &&
                                   worked(mpCoder->ProcessMessage(MFT_MESSAGE_NOTIFY_BEGIN_STREAMING, 0)) && worked(mpCoder->ProcessMessage(MFT_MESSAGE_NOTIFY_START_OF_STREAM, 0));
            CORE_ASSERT(mCount == 0);
            return isStarted;
        }

        void WindowsCoder::set(const GUID& what, ULONG value) const
        {
            VARIANT given{};
            given.vt = VT_UI4;
            given.ulVal = value;
            CORE_ASSERT(mpKnobs.get() != nullptr);
            (void)mpKnobs->SetValue(&what, &given); // Not all of them have all of these, and they work without
        }

        void WindowsCoder::setFlag(const GUID& what, bool value) const
        {
            VARIANT given{};
            given.vt = VT_BOOL;
            given.boolVal = value ? VARIANT_TRUE : VARIANT_FALSE;
            CORE_ASSERT(mpKnobs.get() != nullptr);
            (void)mpKnobs->SetValue(&what, &given); // As above
        }

        bool WindowsCoder::describeSize(IMFMediaType& type) const
        {
            CORE_ASSERT(mShape.width > 0 && mShape.height > 0);
            CORE_ASSERT(mShape.rate > 0);
            return worked(type.SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video)) && worked(MFSetAttributeSize(&type, MF_MT_FRAME_SIZE, (UINT32)mShape.width, (UINT32)mShape.height)) &&
                   worked(MFSetAttributeRatio(&type, MF_MT_FRAME_RATE, (UINT32)mShape.rate, 1)) && worked(MFSetAttributeRatio(&type, MF_MT_PIXEL_ASPECT_RATIO, 1, 1)) &&
                   worked(type.SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive)) && worked(type.SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235)) &&
                   worked(type.SetUINT32(MF_MT_YUV_MATRIX, MFVideoTransferMatrix_BT709)) && worked(type.SetUINT32(MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709)) &&
                   worked(type.SetUINT32(MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709));
        }

        bool WindowsCoder::describeOutput()
        {
            Held<IMFMediaType> pType;
            if (!worked(mFoundation.pMakeType(pType.fill())) || !describeSize(*pType.get()))
            {
                return false;
            }
            CORE_ASSERT(mpCoder.get() != nullptr);
            CORE_ASSERT(mShape.bitsPerSecond > 0);
            return worked(pType->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264)) && worked(pType->SetUINT32(MF_MT_AVG_BITRATE, (UINT32)mShape.bitsPerSecond)) &&
                   worked(pType->SetUINT32(MF_MT_MPEG2_PROFILE, eAVEncH264VProfile_High)) && worked(mpCoder->SetOutputType(0, pType.get(), 0));
        }

        bool WindowsCoder::describeInput()
        {
            Held<IMFMediaType> pType;
            CORE_ASSERT(mpCoder.get() != nullptr);
            return worked(mFoundation.pMakeType(pType.fill())) && describeSize(*pType.get()) && worked(pType->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_NV12)) &&
                   worked(mpCoder->SetInputType(0, pType.get(), 0));
        }

        // Those that work beside us say when they want something and when they have something
        bool WindowsCoder::waitFor(MediaEventType wanted)
        {
            const ULONGLONG start = GetTickCount64();
            int& said = wanted == METransformNeedInput ? mInputsWanted : mOutputsReady;
            CORE_ASSERT(mpEvents.get() != nullptr);
            CORE_ASSERT(wanted == METransformNeedInput || wanted == METransformHaveOutput);
            // Bounded: by how long it may take
            while (said == 0 && GetTickCount64() - start < LONGEST_WAIT)
            {
                Held<IMFMediaEvent> pEvent;
                MediaEventType type = MEUnknown;
                const HRESULT result = mpEvents->GetEvent(MF_EVENT_FLAG_NO_WAIT, pEvent.fill());
                if (result == MF_E_NO_EVENTS_AVAILABLE)
                {
                    Sleep(1);
                }
                else if (!worked(result) || !worked(pEvent->GetType(&type)))
                {
                    return false;
                }
                mInputsWanted += type == METransformNeedInput ? 1 : 0;
                mOutputsReady += type == METransformHaveOutput ? 1 : 0;
            }
            if (said == 0)
            {
                return false;
            }
            said--;
            return true;
        }

        bool WindowsCoder::give(const std::vector<std::uint8_t>& planes)
        {
            const std::size_t width = (std::size_t)mShape.width;
            const std::size_t height = (std::size_t)mShape.height;
            const std::size_t rowBytes = (width + BLOCK - 1) / BLOCK * BLOCK;
            const std::size_t rows = (height + BLOCK - 1) / BLOCK * BLOCK;
            const DWORD size = (DWORD)(width * height * 3 / 2);
            Held<IMFMediaBuffer> pBuffer;
            Held<IMFSample> pSample;
            BYTE* pTo = nullptr;
            if (!CORE_ASSERT(planes.size() == rowBytes * rows * 3 / 2) || !worked(mFoundation.pMakeBuffer(size, pBuffer.fill())) || !worked(pBuffer->Lock(&pTo, nullptr, nullptr)))
            {
                return false;
            }
            for (std::size_t y = 0; y < height * 3 / 2; y++) // The colours come after all the rows there's room for
            {
                const std::size_t from = y < height ? y : rows + y - height;
                std::memcpy(pTo + y * width, planes.data() + from * rowBytes, width);
            }
            const LONGLONG each = SECOND / mShape.rate;
            CORE_ASSERT(each > 0);
            return worked(pBuffer->Unlock()) && worked(pBuffer->SetCurrentLength(size)) && worked(mFoundation.pMakeSample(pSample.fill())) && worked(pSample->AddBuffer(pBuffer.get())) &&
                   worked(pSample->SetSampleTime((LONGLONG)mCount * each)) && worked(pSample->SetSampleDuration(each)) && worked(mpCoder->ProcessInput(0, pSample.get(), 0));
        }

        // Whoever watches needs to know what kind of video it is, which some only say beside it
        void WindowsCoder::addHead(std::vector<std::uint8_t>& bytes) const
        {
            constexpr std::uint8_t KIND = 0x1f; // Of a part of video, in its first byte
            constexpr std::uint8_t ABOUT = 7;
            constexpr std::array<std::uint8_t, 3> START = { 0, 0, 1 };
            const auto it = std::search(bytes.begin(), bytes.end(), START.begin(), START.end());
            const std::size_t first = (std::size_t)(it - bytes.begin()) + START.size();
            Held<IMFMediaType> pType;
            UINT32 size = 0;
            CORE_ASSERT(!bytes.empty());
            for (std::size_t i = first; i < std::min(bytes.size(), first + 64); i++)
            {
                const bool isStart = i == first || std::equal(START.begin(), START.end(), bytes.begin() + (std::ptrdiff_t)(i - START.size()));
                if (isStart && (bytes[i] & KIND) == ABOUT)
                {
                    return;
                }
            }
            if (!worked(mpCoder->GetOutputCurrentType(0, pType.fill())) || !worked(pType->GetBlobSize(MF_MT_MPEG_SEQUENCE_HEADER, &size)) || size == 0)
            {
                return;
            }
            std::vector<std::uint8_t> head(size);
            if (worked(pType->GetBlob(MF_MT_MPEG_SEQUENCE_HEADER, head.data(), size, nullptr)))
            {
                bytes.insert(bytes.begin(), head.begin(), head.end());
            }
            CORE_ASSERT(bytes.size() >= first);
        }

        bool WindowsCoder::readSample(IMFSample& sample, bool& isWhole, std::vector<std::uint8_t>& bytes) const
        {
            Held<IMFMediaBuffer> pBuffer;
            BYTE* pFrom = nullptr;
            DWORD size = 0;
            if (!worked(sample.ConvertToContiguousBuffer(pBuffer.fill())) || !worked(pBuffer->Lock(&pFrom, nullptr, &size)))
            {
                return false;
            }
            CORE_ASSERT(size > 0);
            CORE_ASSERT(pFrom != nullptr);
            bytes.assign(pFrom, pFrom + size);
            isWhole = MFGetAttributeUINT32(&sample, MFSampleExtension_CleanPoint, FALSE) != FALSE;
            if (isWhole)
            {
                addHead(bytes);
            }
            return worked(pBuffer->Unlock());
        }

        bool WindowsCoder::collect(bool& isWhole, std::vector<std::uint8_t>& bytes)
        {
            constexpr int MOST_TRIES = 3; // It may settle on something first
            const bool bringsOwn = (mOutput.dwFlags & (MFT_OUTPUT_STREAM_PROVIDES_SAMPLES | MFT_OUTPUT_STREAM_CAN_PROVIDE_SAMPLES)) != 0;
            CORE_ASSERT(mpCoder.get() != nullptr);
            for (int i = 0; i < MOST_TRIES; i++)
            {
                Held<IMFSample> pSample;
                Held<IMFMediaBuffer> pBuffer;
                DWORD status = 0;
                if (!bringsOwn && (!worked(mFoundation.pMakeSample(pSample.fill())) || !worked(mFoundation.pMakeBuffer(mOutput.cbSize, pBuffer.fill())) || !worked(pSample->AddBuffer(pBuffer.get()))))
                {
                    return false;
                }
                MFT_OUTPUT_DATA_BUFFER data{ 0, pSample.get(), 0, nullptr };
                const HRESULT result = mpCoder->ProcessOutput(0, 1, &data, &status);
                Held<IMFCollection> pEvents;
                *pEvents.fill() = data.pEvents;
                if (bringsOwn)
                {
                    *pSample.fill() = data.pSample;
                }
                if (result != MF_E_TRANSFORM_STREAM_CHANGE)
                {
                    return worked(result) && CORE_ASSERT(pSample.get() != nullptr) && readSample(*pSample.get(), isWhole, bytes);
                }
                Held<IMFMediaType> pType;
                if (!worked(mpCoder->GetOutputAvailableType(0, 0, pType.fill())) || !worked(mpCoder->SetOutputType(0, pType.get(), 0)) || (mpEvents.get() != nullptr && !waitFor(METransformHaveOutput)))
                {
                    return false;
                }
            }
            return false;
        }

        bool WindowsCoder::encode(const std::vector<std::uint8_t>& planes, bool& isWhole, std::vector<std::uint8_t>& bytes)
        {
            CORE_ASSERT(mpCoder.get() != nullptr);
            if (isWhole && mCount > 0 && mpKnobs.get() != nullptr)
            {
                set(CODECAPI_AVEncVideoForceKeyFrame, 1);
            }
            const bool isBeside = mpEvents.get() != nullptr;
            const bool isGiven = (!isBeside || waitFor(METransformNeedInput)) && give(planes);
            mCount++;
            CORE_ASSERT(mCount > 0);
            return isGiven && (!isBeside || waitFor(METransformHaveOutput)) && collect(isWhole, bytes);
        }
    }

    bool hasSystemCoder()
    {
        return true;
    }

    std::unique_ptr<SystemCoder> makeSystemCoder(const engine::graphics::VideoShape& shape, SystemVideo::Maker maker)
    {
        std::unique_ptr<WindowsCoder> pCoder = std::make_unique<WindowsCoder>(shape);
        CORE_ASSERT(shape.width % 2 == 0 && shape.height % 2 == 0);
        CORE_ASSERT(shape.rate > 0);
        return pCoder->start(maker) ? std::unique_ptr<SystemCoder>(std::move(pCoder)) : nullptr;
    }
}

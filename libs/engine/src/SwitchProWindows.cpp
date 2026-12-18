#include "engine/SwitchProController.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstring>
#include <cwctype>
#include <string>
#include <vector>

#include <core/Assert.h>

// Kept apart from raylib, whose names clash with the Windows headers
#define WIN32_LEAN_AND_MEAN
#undef NOMINMAX
#define NOMINMAX
#include <windows.h>

#include <hidsdi.h> // Brings in hidpi.h and hidusage.h with the types they need
#include <setupapi.h>

namespace engine
{
    namespace
    {
        const unsigned short kNintendo = 0x057E;
        const unsigned short kProController = 0x2009;
        const double kSearchInterval = 2.0;
        const double kLiveWindow = 0.5;
        const double kRumbleInterval = 0.05; // It stops by itself when it isn't told again
        const DWORD kMostDevices = 1024; // To look through in a search
        const int kMostReports = 32; // To read in an update

        // Told from its path, since even opening some devices, such as headphones with volume buttons, can disturb them
        bool isProControllerPath(std::wstring path)
        {
            std::transform(path.begin(), path.end(), path.begin(), [](wchar_t c) { return (wchar_t)std::towlower(c); });
            return path.find(L"057e") != std::wstring::npos && path.find(L"2009") != std::wstring::npos;
        }
    }

    struct SwitchProController::Device
    {
        static constexpr std::size_t MAX_REPORT = 1024;

        HANDLE handle = INVALID_HANDLE_VALUE;
        HANDLE readEvent = nullptr;
        OVERLAPPED readOverlap{};
        bool reading = false;
        std::vector<unsigned char> input;
        std::size_t outputLength = 49;
        unsigned char counter = 0;
        double lastRequest = 0.0;
        std::array<unsigned char, MAX_REPORT> rumbleReport{}; // Kept, as it's sent in the background
        OVERLAPPED rumbleOverlap{};
        bool isSendingRumble = false;

        ~Device()
        {
            CORE_ASSERT(handle != INVALID_HANDLE_VALUE || !reading);
            if (handle != INVALID_HANDLE_VALUE)
            {
                CancelIo(handle);
                DWORD sent = 0;
                if (isSendingRumble && !GetOverlappedResult(handle, &rumbleOverlap, &sent, TRUE))
                {
                    isSendingRumble = false; // Cancelled, as it should be
                }
                CloseHandle(handle);
            }
            if (readEvent != nullptr)
            {
                CloseHandle(readEvent);
            }
            if (rumbleOverlap.hEvent != nullptr)
            {
                CloseHandle(rumbleOverlap.hEvent);
            }
        }

        // Without waiting for it, as that could take longer than a frame. Skipped while the last is still on its way.
        void sendRumble(const std::array<unsigned char, 4>& side)
        {
            DWORD sent = 0;
            if (isSendingRumble && !GetOverlappedResult(handle, &rumbleOverlap, &sent, FALSE) && GetLastError() == ERROR_IO_INCOMPLETE)
            {
                return;
            }
            if (rumbleOverlap.hEvent == nullptr)
            {
                rumbleOverlap.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            }
            if (!CORE_ASSERT(rumbleOverlap.hEvent != nullptr) || !CORE_ASSERT(outputLength <= rumbleReport.size()))
            {
                return;
            }
            ResetEvent(rumbleOverlap.hEvent);
            rumbleReport.fill(0);
            rumbleReport[0] = 0x10;
            rumbleReport[1] = (unsigned char)(counter++ & 0x0F);
            std::copy(side.begin(), side.end(), rumbleReport.begin() + 2);
            std::copy(side.begin(), side.end(), rumbleReport.begin() + 6);
            isSendingRumble = !WriteFile(handle, rumbleReport.data(), (DWORD)outputLength, nullptr, &rumbleOverlap) && GetLastError() == ERROR_IO_PENDING;
        }

        [[nodiscard]] bool write(const unsigned char* pData, std::size_t size)
        {
            unsigned char report[MAX_REPORT] = {};
            const std::size_t length = std::max(outputLength, size);
            if (!CORE_ASSERT(pData != nullptr) || !CORE_ASSERT(length <= MAX_REPORT))
            {
                return false;
            }
            std::memcpy(report, pData, size);

            OVERLAPPED overlap{};
            overlap.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            DWORD written = 0;
            BOOL ok = WriteFile(handle, report, (DWORD)length, &written, &overlap);
            if (!ok && GetLastError() == ERROR_IO_PENDING)
            {
                if (WaitForSingleObject(overlap.hEvent, 30) == WAIT_OBJECT_0)
                {
                    ok = GetOverlappedResult(handle, &overlap, &written, FALSE);
                }
                else
                {
                    CancelIo(handle);
                    ok = FALSE;
                }
            }
            CloseHandle(overlap.hEvent);
            if (!ok)
            {
                ok = HidD_SetOutputReport(handle, report, (ULONG)length);
            }
            return ok == TRUE;
        }

        // Subcommands ride on output report 1 with a packet counter and neutral rumble data
        [[nodiscard]] bool subcommand(unsigned char id, const unsigned char* pArgs, std::size_t count)
        {
            unsigned char data[64] = {};
            if (!CORE_ASSERT(pArgs != nullptr) || !CORE_ASSERT(11 + count <= sizeof(data)))
            {
                return false;
            }
            const unsigned char neutralRumble[8] = { 0x00, 0x01, 0x40, 0x40, 0x00, 0x01, 0x40, 0x40 };
            data[0] = 0x01;
            data[1] = (unsigned char)(counter++ & 0x0F);
            std::memcpy(data + 2, neutralRumble, sizeof(neutralRumble));
            data[10] = id;
            std::memcpy(data + 11, pArgs, count);
            return write(data, 11 + count);
        }

        // Asks for full reports with buttons and sticks. Over USB a handshake comes first; Bluetooth refuses that, which
        // doesn't matter. If nothing gets through, update() asks again later.
        void requestFullReports(double now)
        {
            const unsigned char handshake[2] = { 0x80, 0x02 };
            const unsigned char noTimeout[2] = { 0x80, 0x04 };
            const unsigned char fullMode = 0x30;
            (void)write(handshake, sizeof(handshake));
            (void)write(noTimeout, sizeof(noTimeout));
            (void)subcommand(0x03, &fullMode, 1);
            const unsigned char isShaking = 1;
            (void)subcommand(0x48, &isShaking, 1); // It's just still if this doesn't get through
            lastRequest = now;
        }
    };

    SwitchProController::SwitchProController() = default;

    SwitchProController::~SwitchProController() = default;

    bool SwitchProController::isOpen() const
    {
        return mpDevice != nullptr;
    }

    bool SwitchProController::isLive(double now) const
    {
        if (!CORE_ASSERT(now >= 0.0))
        {
            return false;
        }
        return mpDevice != nullptr && mLastReport >= 0.0 && now - mLastReport <= kLiveWindow;
    }

    namespace
    {
        // The device's path, or empty when it isn't a Pro Controller or Windows won't say
        std::wstring proControllerPath(HDEVINFO devices, SP_DEVICE_INTERFACE_DATA& found)
        {
            if (!CORE_ASSERT(devices != INVALID_HANDLE_VALUE))
            {
                return {};
            }

            DWORD size = 0;
            SetupDiGetDeviceInterfaceDetailW(devices, &found, nullptr, 0, &size, nullptr);
            if (size == 0)
            {
                return {};
            }
            std::vector<unsigned char> buffer(size);
            SP_DEVICE_INTERFACE_DETAIL_DATA_W* pDetail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buffer.data());
            CORE_ASSERT(size >= sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W));
            pDetail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
            if (!SetupDiGetDeviceInterfaceDetailW(devices, &found, pDetail, size, nullptr, nullptr))
            {
                return {};
            }
            const std::wstring path = pDetail->DevicePath;
            return isProControllerPath(path) ? path : std::wstring();
        }

        bool isProController(HANDLE handle)
        {
            if (!CORE_ASSERT(handle != INVALID_HANDLE_VALUE))
            {
                return false;
            }
            HIDD_ATTRIBUTES attributes{};
            attributes.Size = sizeof(attributes);
            return HidD_GetAttributes(handle, &attributes) && attributes.VendorID == kNintendo && attributes.ProductID == kProController;
        }

        HIDP_CAPS readCapabilities(HANDLE handle)
        {
            CORE_ASSERT(handle != INVALID_HANDLE_VALUE);
            HIDP_CAPS caps{};
            PHIDP_PREPARSED_DATA pPreparsed = nullptr;
            if (HidD_GetPreparsedData(handle, &pPreparsed))
            {
                HidP_GetCaps(pPreparsed, &caps);
                HidD_FreePreparsedData(pPreparsed);
            }
            return caps;
        }
    }

    std::unique_ptr<SwitchProController::Device> SwitchProController::open(const std::wstring& path, double now)
    {
        if (!CORE_ASSERT(now >= 0.0))
        {
            return nullptr;
        }
        if (!CORE_ASSERT(!path.empty()))
        {
            return nullptr;
        }
        HANDLE handle = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                                    FILE_FLAG_OVERLAPPED, nullptr);
        if (handle == INVALID_HANDLE_VALUE)
        {
            return nullptr;
        }
        std::unique_ptr<Device> pDevice = std::make_unique<Device>(); // Closes the handle if this gives up
        pDevice->handle = handle;
        if (!isProController(handle))
        {
            return nullptr;
        }

        const HIDP_CAPS caps = readCapabilities(handle);
        pDevice->input.resize(caps.InputReportByteLength > 0 ? caps.InputReportByteLength : 362);
        pDevice->outputLength = caps.OutputReportByteLength > 0 ? caps.OutputReportByteLength : 49;
        pDevice->readEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        pDevice->readOverlap.hEvent = pDevice->readEvent;
        CORE_ASSERT(pDevice->readEvent != nullptr);
        pDevice->requestFullReports(now);
        return pDevice;
    }

    std::unique_ptr<SwitchProController::Device> SwitchProController::search(double now)
    {
        if (!CORE_ASSERT(now >= 0.0))
        {
            return nullptr;
        }

        GUID hidGuid;
        HidD_GetHidGuid(&hidGuid);
        HDEVINFO devices = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
        if (devices == INVALID_HANDLE_VALUE)
        {
            return nullptr;
        }

        std::unique_ptr<Device> pFound;
        SP_DEVICE_INTERFACE_DATA found{};
        found.cbSize = sizeof(found);
        for (DWORD i = 0; i < kMostDevices && pFound == nullptr && SetupDiEnumDeviceInterfaces(devices, nullptr, &hidGuid, i, &found); ++i)
        {
            const std::wstring path = proControllerPath(devices, found);
            if (!path.empty())
            {
                pFound = open(path, now);
            }
        }
        SetupDiDestroyDeviceInfoList(devices);
        return pFound;
    }

    void SwitchProController::close()
    {
        mpDevice.reset();
        mState = SwitchProState{};
        mLastReport = -1.0;
    }

    bool SwitchProController::findDevice(double now, bool nintendoConnected)
    {
        if (!CORE_ASSERT(now >= 0.0) || !CORE_ASSERT(mReports >= 0))
        {
            return false;
        }
        if (mpDevice != nullptr)
        {
            return true;
        }
        if (mSearch.valid())
        {
            if (mSearch.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
            {
                return false;
            }
            mpDevice = mSearch.get();
            mReports = 0;
            mLastReport = -1.0;
            if (mpDevice != nullptr)
            {
                return true;
            }
        }
        if (nintendoConnected && now >= mNextSearch)
        {
            mNextSearch = now + kSearchInterval;
            mSearch = std::async(std::launch::async, &SwitchProController::search, now);
        }
        return false;
    }

    SwitchProController::Read SwitchProController::readReport(double now)
    {
        if (!CORE_ASSERT(mpDevice != nullptr))
        {
            return Read::LOST;
        }
        Device& device = *mpDevice;
        CORE_ASSERT(!device.input.empty());
        DWORD got = 0;
        if (!device.reading)
        {
            ResetEvent(device.readEvent);
            if (ReadFile(device.handle, device.input.data(), (DWORD)device.input.size(), &got, &device.readOverlap))
            {
                parse(device.input.data(), got, now);
                return Read::REPORT;
            }
            if (GetLastError() != ERROR_IO_PENDING)
            {
                return Read::LOST;
            }
            device.reading = true;
        }
        if (!GetOverlappedResult(device.handle, &device.readOverlap, &got, FALSE))
        {
            return GetLastError() == ERROR_IO_INCOMPLETE ? Read::NOTHING_YET : Read::LOST; // Lost when unplugged or switched off
        }
        device.reading = false;
        parse(device.input.data(), got, now);
        return Read::REPORT;
    }

    void SwitchProController::rumble(float heavy, float light, double until)
    {
        CORE_ASSERT(std::isfinite(until) && until >= 0.0);
        mRumble = makeRumble(heavy, light);
        mRumbleUntil = until;
        mNextRumble = 0.0;
    }

    void SwitchProController::updateRumble(double now)
    {
        if (mRumbleUntil < 0.0 || now < mNextRumble || !CORE_ASSERT(mpDevice != nullptr))
        {
            return;
        }
        const bool isOver = now >= mRumbleUntil;
        mpDevice->sendRumble(isOver ? makeRumble(0.0f, 0.0f) : mRumble);
        mNextRumble = now + kRumbleInterval;
        // Told to stop for a little while, in case one of those doesn't arrive
        mRumbleUntil = now >= mRumbleUntil + kRumbleInterval * 3.0 ? -1.0 : mRumbleUntil;
        CORE_ASSERT(mNextRumble > now);
    }

    void SwitchProController::update(double now, bool nintendoConnected)
    {
        if (!CORE_ASSERT(std::isfinite(now)))
        {
            return;
        }

        CORE_ASSERT(now >= 0.0);
        if (!findDevice(now, nintendoConnected))
        {
            return;
        }
        Read result = Read::REPORT;
        for (int i = 0; i < kMostReports && result == Read::REPORT; ++i)
        {
            result = readReport(now);
        }
        if (result == Read::LOST)
        {
            close();
            return;
        }
        updateRumble(now);

        // A controller that stays quiet may have missed the request, or been reset by another program
        const bool quiet = mLastReport < 0.0 || now - mLastReport > 1.0;
        if (quiet && now - mpDevice->lastRequest > 3.0)
        {
            mpDevice->requestFullReports(now);
        }
    }
}

#include "CrashNotes.h"

#include <algorithm>
#include <chrono>
#include <cstring>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        double getSeconds()
        {
            return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        }
    }

    void CrashText::add(const char* pText)
    {
        CORE_ASSERT(mLength < mText.size());
        if (pText == nullptr)
        {
            return;
        }
        const std::size_t length = std::min(std::strlen(pText), mText.size() - 1 - mLength);
        std::memcpy(mText.data() + mLength, pText, length);
        mLength += length;
        mText[mLength] = '\0';
        CORE_ASSERT(mLength < mText.size());
    }

    void CrashText::addNumber(unsigned long long number)
    {
        std::array<char, 24> digits{};
        std::size_t at = digits.size() - 1;
        do // Bounded: a number has at most 20 digits
        {
            at--;
            digits[at] = (char)('0' + number % 10);
            number /= 10;
        } while (number > 0);
        CORE_ASSERT(at < digits.size());
        add(digits.data() + at);
    }

    void CrashText::addAddress(unsigned long long address)
    {
        constexpr int DIGITS = 16;
        std::array<char, DIGITS + 1> digits{};
        int shift = (DIGITS - 1) * 4;
        // Bounded: it gets smaller every time
        while (shift > 0 && (address >> shift) == 0)
        {
            shift -= 4;
        }
        for (std::size_t i = 0; shift >= 0; shift -= 4, i++)
        {
            CORE_ASSERT(i < DIGITS);
            digits[i] = "0123456789abcdef"[(address >> shift) & 0xF];
        }
        add("0x");
        add(digits.data());
    }

    void CrashNotes::copy(std::span<char> to, const char* pText)
    {
        CORE_ASSERT(!to.empty());
        CORE_ASSERT(pText != nullptr);
        const std::size_t length = std::min(std::strlen(pText), to.size() - 1);
        std::memcpy(to.data(), pText, length);
        to[length] = '\0';
    }

    void CrashNotes::begin(const char* pTitle, const char* pVersion, const char* pStarted)
    {
        copy(mTitle, pTitle);
        copy(mVersion, pVersion);
        copy(mStarted, pStarted);
        mStartSeconds = getSeconds();
    }

    void CrashNotes::setFact(const char* pName, const char* pValue)
    {
        const std::size_t count = mFactCount.load();
        CORE_ASSERT(count <= mFacts.size());
        for (std::size_t i = 0; i < count; i++)
        {
            if (std::strncmp(mFacts[i].name.data(), pName, mFacts[i].name.size() - 1) == 0)
            {
                copy(mFacts[i].value, pValue);
                return;
            }
        }
        if (CORE_ASSERT(count < mFacts.size()))
        {
            copy(mFacts[count].name, pName);
            copy(mFacts[count].value, pValue);
            mFactCount.store(count + 1);
        }
    }

    void CrashNotes::addLine(const char* pLevel, const char* pText)
    {
        const std::size_t number = mLineCount.fetch_add(1);
        Line& line = number < mFirst.size() ? mFirst[number] : mLast[(number - mFirst.size()) % mLast.size()];
        copy(line, pLevel);
        const std::size_t length = std::strlen(line.data());
        CORE_ASSERT(length < line.size());
        copy(std::span<char>(line).subspan(length), pText);
        CORE_ASSERT(line.back() == '\0');
    }

    void CrashNotes::writeLines(CrashText& text) const
    {
        const std::size_t count = mLineCount.load();
        text.add("\nThe log\n");
        for (std::size_t i = 0; i < std::min(count, mFirst.size()); i++)
        {
            text.add("  ");
            text.add(mFirst[i].data());
            text.add("\n");
        }
        const std::size_t later = count - std::min(count, mFirst.size());
        const std::size_t shown = std::min(later, mLast.size());
        CORE_ASSERT(shown <= later);
        if (later > shown)
        {
            text.add("  ... ");
            text.addNumber(later - shown);
            text.add(" more ...\n");
        }
        for (std::size_t i = later - shown; i < later; i++)
        {
            text.add("  ");
            text.add(mLast[i % mLast.size()].data());
            text.add("\n");
        }
        CORE_ASSERT(text.getLength() > 0);
    }

    void CrashNotes::write(CrashText& text, const char* pReason, std::span<const CrashFrame> frames) const
    {
        CORE_ASSERT(pReason != nullptr);
        text.clear();
        text.add(mTitle.data());
        text.add(" ");
        text.add(mVersion.data());
        text.add(" stopped: ");
        text.add(pReason);
        text.add("\nStarted ");
        text.add(mStarted.data());
        text.add(", and ran for ");
        text.addNumber((unsigned long long)std::max(getSeconds() - mStartSeconds, 0.0));
        text.add(" seconds\n");
        for (std::size_t i = 0; i < mFactCount.load(); i++)
        {
            text.add(mFacts[i].name.data());
            text.add(": ");
            text.add(mFacts[i].value.data());
            text.add("\n");
        }
        text.add("\nWhat was running, latest first\n");
        for (const CrashFrame& frame : frames)
        {
            text.add("  ");
            text.add(frame.text.data());
            text.add("\n");
        }
        const int failed = core::getNumFailedAsserts();
        text.add(failed > 0 ? "\nChecks that had failed\n" : "");
        for (int i = 0; i < std::min(failed, core::MAX_KEPT_ASSERTS); i++)
        {
            const core::FailedAssert check = core::getFailedAssert(i);
            text.add("  ");
            text.add(check.pCondition);
            text.add(" (");
            text.add(check.pFile);
            text.add(":");
            text.addNumber((unsigned long long)check.line);
            text.add(")\n");
        }
        writeLines(text);
    }

    CrashNotes& getCrashNotes()
    {
        static CrashNotes notes;
        return notes;
    }
}

#include "engine/SwitchProController.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        const unsigned char kSimpleReport = 0x3F;

        // Sticks report 12 bits; 1600 either side of centre is about where a typical stick tops out
        float stickValue(int raw)
        {
            return std::clamp((float)(raw - 2048) / 1600.0f, -1.0f, 1.0f);
        }

        float wideStickValue(int raw)
        {
            return std::clamp((float)(raw - 32768) / 32768.0f, -1.0f, 1.0f);
        }

        bool hasBit(unsigned char byte, int bit)
        {
            return (byte & bit) != 0;
        }

        // Full reports: three button bytes (right side, shared, left side) then two packed 12-bit sticks
        SwitchProState readFullReport(const unsigned char* pData)
        {
            SwitchProState state;
            if (!CORE_ASSERT(pData != nullptr) || !CORE_ASSERT(pData[0] != kSimpleReport))
            {
                return state;
            }
            const unsigned char right = pData[3];
            const unsigned char shared = pData[4];
            const unsigned char left = pData[5];
            state.y = hasBit(right, 0x01);
            state.x = hasBit(right, 0x02);
            state.b = hasBit(right, 0x04);
            state.a = hasBit(right, 0x08);
            state.r = hasBit(right, 0x40);
            state.zr = hasBit(right, 0x80);
            state.minus = hasBit(shared, 0x01);
            state.plus = hasBit(shared, 0x02);
            state.rightStick = hasBit(shared, 0x04);
            state.leftStick = hasBit(shared, 0x08);
            state.home = hasBit(shared, 0x10);
            state.capture = hasBit(shared, 0x20);
            state.down = hasBit(left, 0x01);
            state.up = hasBit(left, 0x02);
            state.right = hasBit(left, 0x04);
            state.left = hasBit(left, 0x08);
            state.l = hasBit(left, 0x40);
            state.zl = hasBit(left, 0x80);
            state.leftX = stickValue(pData[6] | ((pData[7] & 0x0F) << 8));
            state.leftY = stickValue((pData[7] >> 4) | (pData[8] << 4));
            state.rightX = stickValue(pData[9] | ((pData[10] & 0x0F) << 8));
            state.rightY = stickValue((pData[10] >> 4) | (pData[11] << 4));
            return state;
        }

        // Simple reports: two button bytes, a hat, then four 16-bit sticks with down as positive
        SwitchProState readSimpleReport(const unsigned char* pData)
        {
            SwitchProState state;
            if (!CORE_ASSERT(pData != nullptr) || !CORE_ASSERT(pData[0] == kSimpleReport))
            {
                return state;
            }
            const unsigned char first = pData[1];
            const unsigned char second = pData[2];
            const unsigned char hat = pData[3];
            state.b = hasBit(first, 0x01);
            state.a = hasBit(first, 0x02);
            state.y = hasBit(first, 0x04);
            state.x = hasBit(first, 0x08);
            state.l = hasBit(first, 0x10);
            state.r = hasBit(first, 0x20);
            state.zl = hasBit(first, 0x40);
            state.zr = hasBit(first, 0x80);
            state.minus = hasBit(second, 0x01);
            state.plus = hasBit(second, 0x02);
            state.leftStick = hasBit(second, 0x04);
            state.rightStick = hasBit(second, 0x08);
            state.home = hasBit(second, 0x10);
            state.capture = hasBit(second, 0x20);
            state.up = hat == 7 || hat == 0 || hat == 1;
            state.right = hat >= 1 && hat <= 3;
            state.down = hat >= 3 && hat <= 5;
            state.left = hat >= 5 && hat <= 7;
            state.leftX = wideStickValue(pData[4] | (pData[5] << 8));
            state.leftY = -wideStickValue(pData[6] | (pData[7] << 8));
            state.rightX = wideStickValue(pData[8] | (pData[9] << 8));
            state.rightY = -wideStickValue(pData[10] | (pData[11] << 8));
            return state;
        }
    }

    std::array<unsigned char, 4> SwitchProController::makeRumble(float heavy, float light)
    {
        // The controller has a hundred levels, closer together the quieter they are
        const auto getLevel = [](float strength)
        {
            constexpr float LEVELS = 100.0f;
            return (int)std::lround(LEVELS * std::sqrt(std::clamp(strength, 0.0f, 1.0f)));
        };
        CORE_ASSERT(std::isfinite(heavy) && std::isfinite(light));
        const int low = getLevel(heavy);
        const int high = getLevel(light);
        // At about 160 and 320 shakes a second, where it's strongest
        std::array<unsigned char, 4> data = { 0x00, 0x01, 0x40, 0x40 };
        data[1] = (unsigned char)(data[1] | (high * 2));
        data[2] = (unsigned char)(data[2] | ((low % 2) << 7));
        data[3] = (unsigned char)(data[3] + low / 2);
        CORE_ASSERT(data[3] <= 0x72);
        return data;
    }

    void SwitchProController::parse(const unsigned char* pData, unsigned long length, double now)
    {
        if (length < 12 || !CORE_ASSERT(pData != nullptr))
        {
            return;
        }
        const unsigned char id = pData[0];
        const bool isSimple = id == kSimpleReport;
        if (!isSimple && id != 0x30 && id != 0x21 && id != 0x31)
        {
            return;
        }

        mState = isSimple ? readSimpleReport(pData) : readFullReport(pData);
        mLastReport = now;
        ++mReports;
        mReportId = id;
        std::copy_n(pData + (isSimple ? 1 : 3), 3, mButtonBytes);
        CORE_ASSERT(mReports > 0);
    }
}

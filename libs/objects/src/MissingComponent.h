#pragma once

#include "objects/Component.h"

namespace objects
{
    // Stands in for a component whose code isn't there, such as one that was renamed, so that its values aren't lost
    class MissingComponent : public Component
    {
    public:
        core::Data save() override { return mValues; }
        void load(const core::Data& data) override { mValues = data; }
        [[nodiscard]] bool isMissing() const override { return true; }

    private:
        core::Data mValues = core::Data::makeGroup();
    };
}

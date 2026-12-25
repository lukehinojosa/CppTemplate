#pragma once

#include <span>
#include <string>
#include <vector>

#include <core/FixedVector.h>

#include "Element.h"
#include "Input.h"
#include "Painter.h"
#include "TextEdit.h"
#include "Theme.h"

namespace engine
{
    class InputSystem;
    class SoundBank;
}

namespace ui
{
    // A menu or on-screen display. Add its elements once, then each frame update() it, ask what was clicked and draw()
    // it. Distances are in GUI units, of which the window is about 1280 across. See "Menus" in the README.
    class Canvas
    {
    public:
        explicit Canvas(Theme& theme);
        Canvas(const Canvas&) = delete;
        Canvas& operator=(const Canvas&) = delete;

        // Adding elements. Each goes after the others in its parent, and looks as one of the theme's styles says.
        Id addBox(Id parent, Flow flow, const std::string& style = "plain");
        // One that's too tall for the screen scrolls, unless setSize() gave it a height
        Id addPanel(Id parent = ROOT) { return addBox(parent, Flow::COLUMN, "panel"); }
        Id addRow(Id parent) { return addBox(parent, Flow::ROW); }
        Id addText(Id parent, const std::string& text, const std::string& style = "text");
        Id addImage(Id parent, const engine::Texture& texture, Vector2 size, const std::string& style = "image");
        Id addButton(Id parent, const std::string& text, const std::string& style = "button");
        Id addSlider(Id parent, const std::string& label, const Range& range, float value);
        Id addSwitch(Id parent, const std::string& label, bool isOn);
        Id addPicker(Id parent, const std::string& label, std::vector<std::string> options, int choice);
        // For typing in. The hint shows while it's empty.
        Id addTextBox(Id parent, const std::string& label, const std::string& text, std::size_t mostLetters = 24, const std::string& hint = "");
        // Full at 1
        Id addBar(Id parent, float value, const std::string& style = "bar");
        // Takes up this much, or the given share of what's left over when it's 0
        Id addSpace(Id parent, float size, float share = 0.0f);
        // A column that scrolls when more is in it than fits this height
        Id addList(Id parent, float height);

        // Has only these, in this order, each coming after what it's in. Their numbers are then 1, 2, 3 and so on. Those that were
        // there before carry on with whatever they were doing. For what builds a canvas from something that changes.
        struct Spot
        {
            Id id = ROOT;
            Id parent = ROOT; // Both as they're numbered now
        };
        void rearrange(std::span<const Spot> order);

        // Laying out
        void setAnchor(Id id, Anchor anchor, Vector2 offset = {});
        void setSize(Id id, Vector2 size); // 0 for as much as it needs
        void setShare(Id id, float share); // Of the room left over in its row or column
        void setGap(Id id, float gap);
        void setFlow(Id id, Flow flow) { get(id).flow = flow; }
        // A list, for something with a height of its own
        void setScrolling(Id id, bool isScrolling);

        // Changing how one element looks
        void setStyle(Id id, const std::string& style);
        // One that isn't loaded goes back to the style's
        void setPicture(Id id, const engine::Texture& texture, float slice = 0.0f, float sliceSize = 0.0f);
        void setFrames(Id id, const Frames& frames);
        void setShader(Id id, engine::Shader* pShader);
        void setIdle(Id id, const IdleMotion& idle);
        void setMoves(Id id, const Move& enter, const Move& leave);

        // Changing what it holds. None of these counts as the player's doing.
        void setText(Id id, const char* pText);
        void setValue(Id id, float value);
        void setRange(Id id, const Range& range);
        void setOn(Id id, bool isOn);
        void setChoice(Id id, int choice);
        void setOptions(Id id, std::vector<std::string> options, int choice);
        void setTyped(Id id, const std::string& text);
        void setHint(Id id, const std::string& hint, std::size_t mostLetters);
        // Shows stars in place of the letters, as for a password
        void setSecret(Id id, bool isSecret) { get(id).isSecret = isSecret; }
        void setEnabled(Id id, bool isEnabled);
        // Arrives and leaves with its animation, and takes up no room once it's gone
        void setVisible(Id id, bool isVisible);

        // Animating
        void animate(Id id, Property property, float to, float seconds, Ease kind = Ease::OUT);
        void play(Id id, Effect effect);

        // The whole of it. It starts shown.
        void show();
        void hide();
        [[nodiscard]] bool isShown() const { return mIsShown; }
        // Once it's finished leaving
        [[nodiscard]] bool isGone() const;

        // Where a controller or the keyboard starts, and what accepting presses before anything has been chosen
        void setFirst(Id id) { mFirst = id; }
        // Whether the keyboard and controllers can use it, as they can unless a game needs them for playing meanwhile
        void setUsesKeys(bool usesKeys) { mUsesKeys = usesKeys; }
        // Takes no notice of the player for now, as while something else waits for a key
        void setWaiting(bool isWaiting);
        // To play the theme's sounds with, and one a button has instead of the usual ("none" for silence)
        void setSounds(engine::SoundBank* pSounds) { mpSounds = pSounds; }
        void setSound(Id id, const std::string& sound) { get(id).sound = sound; }

        // Every frame it's in use, before asking what happened
        void update(const engine::InputSystem& input, float dt);
        // With input from elsewhere, and a screen of this many pixels with so many for each GUI unit
        void update(const Input& input, float dt, Vector2 screen, float scale);
        // After that one: says what it used, so the game and other menus leave it alone
        void claimInput();
        void draw();
        // Between engine::beginFlat() and endFlat(), with so many of its pixels for each GUI unit. That can be another number each
        // time, to suit how far off it's seen from.
        void drawInWorld(float pixelsPerUnit);

        // What the player did in the last update(). Pressing Enter in a text box clicks it, and each letter changes it.
        [[nodiscard]] bool isClicked(Id id) const { return mClicked == id; }
        [[nodiscard]] bool isChanged(Id id) const { return mChanged == id; }
        // Escape or a controller's back button
        [[nodiscard]] bool isGoingBack() const { return mIsGoingBack; }
        [[nodiscard]] bool isHovered(Id id) const { return mHovered == id; }
        // Whether the pointer is on any of it that takes clicks
        [[nodiscard]] bool isUsingPointer() const { return mIsUsingPointer; }

        // Whether one of its text boxes is being typed in
        [[nodiscard]] bool isTyping() const { return mTyped != ROOT; }

        [[nodiscard]] bool isVisible(Id id) const { return get(id).isVisible; }
        float getValue(Id id) const { return get(id).value; }
        [[nodiscard]] bool isOn(Id id) const { return get(id).isOn; }
        int getChoice(Id id) const { return (int)get(id).value; }
        const std::string& getText(Id id) const { return get(id).text; }
        const std::string& getTyped(Id id) const { return get(id).valueText; }
        Element::Kind getKind(Id id) const { return get(id).kind; }
        const Range& getRange(Id id) const { return get(id).range; }
        // Where it is on the screen, in GUI units, before anything moves it
        Rectangle getArea(Id id) const { return get(id).area; }
        // The same in pixels, as it's seen right now. None of it while it's hidden.
        Rectangle getSeenArea(Id id) const;
        // The last drawn of any kind that's seen at a place in pixels, or ROOT
        Id findSeen(Vector2 pixel) const;

    private:
        struct Tween
        {
            Id id = ROOT;
            Property property = Property::OPACITY;
            float from = 0.0f;
            float to = 0.0f;
            float seconds = 0.0f;
            float time = 0.0f;
            Ease kind = Ease::OUT;
        };
        static constexpr std::size_t MAX_TWEENS = 64;

        Element& get(Id id);
        const Element& get(Id id) const;
        Id add(Element::Kind kind, Id parent, const std::string& style, const std::string& text);

        // In CanvasLayout.cpp
        void measure();
        void measureElement(Element& element) const;
        Vector2 getContentSize(Element& element) const;
        float getGap(const Element& element) const;
        // Keeps a panel on the screen, scrolling if it has to
        void fitPanel(Element& element) const;
        // Where the things in a list can be seen
        Rectangle getWindow(const Element& list) const;
        [[nodiscard]] bool canScroll(const Element& element) const;
        void arrange(Vector2 screen);
        void placeInside(Element& parent, Element& element) const;
        void startInside(Element& element) const;
        void placeSpaces();
        Pose getPose(const Element& element) const;

        // In Canvas.cpp
        void animateElements(float dt);
        void animateElement(Element& element, float dt) const;
        void animateFocus(float dt);
        const Move& getMove(const Element& element) const;
        void runTweens(float dt);
        float& getProperty(Id id, Property property);
        // Makes it and everything in it arrive again
        void startEntrances(Id id);
        // Whether it can be seen at all
        [[nodiscard]] bool isGone(const Element& element) const { return !isWanted(element) && element.presence <= 0.0f; }
        [[nodiscard]] bool isWanted(const Element& element) const { return element.isVisible && (element.parent != ROOT || mIsShown); }

        // In CanvasInput.cpp
        void usePointer(const Input& input, float dt);
        void startPress(Vector2 point);
        void dragPress(Vector2 point);
        void endPress(Vector2 point);
        void slideTo(Id slider, Vector2 point);
        // Carries on scrolling for a moment after it's let go
        void glide(float dt);
        void useWay(const Input& input, float dt);
        void moveFocus(Vector2 way);
        Id findNext(Id from, Vector2 way) const;
        Id findAt(Vector2 point) const; // Something to click
        Id findBoxAt(Vector2 point) const; // A panel or list
        void scrollTo(Id id);
        void changeBy(Id id, int steps);
        void changeTo(Id id, float value);
        void click(Id id);
        void playSound(const std::string& name) const;
        [[nodiscard]] static bool canUse(const Element& element);
        Id findList(Id id) const;

        // In CanvasTyping.cpp
        void startTyping(Id id);
        void stopTyping();
        void useTyping(const Typing& typing, float dt);
        [[nodiscard]] bool useClipboard(const Typing& typing, bool isSecret);
        // Asks for it with a phone's own keyboard
        void typeWithFingers();
        Rectangle getField(const Element& element) const;
        static std::string getShown(const Element& element);
        // How far along its field a place in the text is, and the other way round
        float findAcross(const Element& element, std::size_t place) const;
        std::size_t findPlace(const Element& element, Vector2 point) const;
        // Keeps the caret in sight when there's more text than fits
        void followCaret(const Element& element);
        void drawTextBox(const Element& element, const Look& look);

        // In CanvasDraw.cpp
        void drawAll(float pixelsPerUnit, bool isOnScreen);
        void drawElement(const Element& element);
        void drawFace(const Element& element, const Look& look);
        void drawShape(const Space& space, const Rectangle& area, const Look& look);
        // A part of an element, in the theme's style for it and the element's own state
        void drawPart(const Element& element, Part part, const Rectangle& area);
        Picture getPicture(const Element& element) const;
        void drawLabel(const Element& element, const Look& look, const char* pText, TextAlign align);
        void drawSlider(const Element& element, const Look& look);
        void drawSwitch(const Element& element, const Look& look);
        void drawPicker(const Element& element, const Look& look);
        void drawBar(const Element& element, const Look& look);
        void drawScroll(const Element& element);
        void drawFocus();

        static Look getLook(const Style& style, const Element& element);
        static Rectangle getInner(const Element& element, const Style& style);
        static float getPart(const Element& element, float value); // How far along its range, from 0 to 1
        Rectangle getSliderTrack(const Element& element) const;
        static Rectangle getPickerArea(const Element& element, const Style& style);
        static void writeValue(Element& element);

        Theme& mTheme;
        Painter mPainter;
        std::vector<Element> mElements;
        core::FixedVector<Tween, MAX_TWEENS> mTweens;
        engine::SoundBank* mpSounds = nullptr;

        float mTime = 0.0f;
        float mScale = 1.0f; // Pixels for each GUI unit
        Vector2 mScreen{}; // In GUI units
        bool mIsShown = true;
        bool mUsesKeys = true;
        bool mIsWaiting = false;
        bool mIsNew = true; // Whatever is held from before it was shown is ignored

        Vector2 mPointer{}; // In GUI units
        Vector2 mPressStart{};
        float mScrollStart = 0.0f;
        bool mWasDown = false;
        bool mIsDragging = false; // A list, rather than pressing something in it
        bool mIsUndecided = false; // Whether a press on a slider is to move it or to scroll
        float mGlide = 0.0f; // How fast the last list dragged is scrolling, in GUI units a second
        Id mGliding = ROOT;
        bool mIsUsingPointer = false;
        Id mHovered = ROOT;
        Id mPressed = ROOT;
        Id mDraggedList = ROOT;
        Id mClicked = ROOT;
        Id mChanged = ROOT;
        bool mIsGoingBack = false;

        TextEdit mEdit; // Of the text box being typed in
        Id mTyped = ROOT; // Which one that is
        float mTypedShift = 0.0f; // How far its text has moved along
        float mCaretTime = 0.0f;
        bool mHasKeyboard = false;

        Id mFirst = ROOT;
        Id mFocus = ROOT;
        bool mIsFocusShown = false; // Only while it's being used without a pointer
        Vector2 mWay{};
        float mUntilRepeat = 0.0f;
        Rectangle mFocusArea{}; // Glides to whatever has the focus
        float mFocusFade = 0.0f;
    };
}

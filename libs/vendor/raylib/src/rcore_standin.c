// CppTemplate addition: lets a whole game run inside part of the window, as the editor does. See libs/vendor/CHANGES.md
//
// Between BeginWindowStandIn() and EndWindowStandIn() the window seems to be only as large as that part, with the mouse
// counted from its corner. Where the drawing goes is up to the caller. rcore.c includes this file at its end.

typedef struct WindowStandInInput {
    char seen[MAX_KEYBOARD_KEYS];           // What was down when it was last looked at
    char ignored[MAX_KEYBOARD_KEYS];        // Went down while it was for something else, so it doesn't count until let go
} WindowStandInInput;

static struct {
    bool isOn;
    Size size;
    Point corner;
    WindowStandInInput keys;
    WindowStandInInput buttons;
    WindowStandInInput touches;             // raylib counts a mouse button as one of these too

    // The window's own, to go back to
    Size screen;
    Size render;
    Size currentFbo;
    Matrix screenScale;
    bool resizedLastFrame;
    double frame;
    char keyboard[sizeof(CORE.Input.Keyboard)];
    Vector2 offset;
    Vector2 scale;
    Vector2 currentWheelMove;
    Vector2 previousPosition;
    Vector2 lastFree;                       // Where the mouse was before anything locked it
    bool isPointed;                         // Something else stands for the mouse, such as a finger on a phone
    Vector2 unpointed;                      // Where the mouse itself is meanwhile
    bool isUnfocused;                       // Another window is in use
    bool cursorOnScreen;
    char currentButtonState[MAX_MOUSE_BUTTONS];
    char previousButtonState[MAX_MOUSE_BUTTONS];
    char currentTouchState[MAX_TOUCH_POINTS];
    char previousTouchState[MAX_TOUCH_POINTS];
} standIn = { 0 };

static void TakeStandInInput(WindowStandInInput *input, char *current, char *previous, int count, bool isFor)
{
    for (int i = 0; i < count; i++)
    {
        input->ignored[i] = (current[i] != 0) && (!isFor || (input->ignored[i] != 0));
        previous[i] = input->seen[i];
        current[i] = (isFor && !input->ignored[i])? current[i] : 0;
        input->seen[i] = current[i];
    }
}

// Before another game starts, so nothing held down now counts for it
void ResetWindowStandIn(void)
{
    memset(&standIn.keys, 0, sizeof(standIn.keys));
    memset(&standIn.buttons, 0, sizeof(standIn.buttons));
    memset(&standIn.touches, 0, sizeof(standIn.touches));
    memcpy(standIn.keys.ignored, CORE.Input.Keyboard.currentKeyState, MAX_KEYBOARD_KEYS);
    memcpy(standIn.buttons.ignored, CORE.Input.Mouse.currentButtonState, MAX_MOUSE_BUTTONS);
    memcpy(standIn.touches.ignored, CORE.Input.Touch.currentTouchState, MAX_TOUCH_POINTS);
    standIn.size = (Size){ 0 };
}

// The scale is how many pixels the game has for each of the window's. How long the last frame took is given too, as time can be held or moved on by a step
void BeginWindowStandIn(int x, int y, int width, int height, float scale, double frameTime, bool hasKeys, bool hasMouse)
{
    if (standIn.isOn) return;
    rlDrawRenderBatchActive();
    standIn.isOn = true;
    standIn.isPointed = false;
    standIn.isUnfocused = FLAG_IS_SET(CORE.Window.flags, FLAG_WINDOW_UNFOCUSED);
    standIn.screen = CORE.Window.screen;
    standIn.render = CORE.Window.render;
    standIn.currentFbo = CORE.Window.currentFbo;
    standIn.screenScale = CORE.Window.screenScale;
    standIn.resizedLastFrame = CORE.Window.resizedLastFrame;
    standIn.frame = CORE.Time.frame;
    memcpy(standIn.keyboard, &CORE.Input.Keyboard, sizeof(standIn.keyboard));
    standIn.offset = CORE.Input.Mouse.offset;
    standIn.scale = CORE.Input.Mouse.scale;
    standIn.currentWheelMove = CORE.Input.Mouse.currentWheelMove;
    standIn.cursorOnScreen = CORE.Input.Mouse.cursorOnScreen;
    memcpy(standIn.currentButtonState, CORE.Input.Mouse.currentButtonState, MAX_MOUSE_BUTTONS);
    memcpy(standIn.previousButtonState, CORE.Input.Mouse.previousButtonState, MAX_MOUSE_BUTTONS);
    memcpy(standIn.currentTouchState, CORE.Input.Touch.currentTouchState, MAX_TOUCH_POINTS);
    memcpy(standIn.previousTouchState, CORE.Input.Touch.previousTouchState, MAX_TOUCH_POINTS);

    const Size size = { (unsigned int)width, (unsigned int)height };
    CORE.Window.resizedLastFrame = (standIn.size.width != size.width) || (standIn.size.height != size.height);
    standIn.size = size;
    standIn.corner = (Point){ x, y };
    CORE.Window.screen = size;
    CORE.Window.currentFbo = size;
    CORE.Window.screenScale = MatrixIdentity();
    CORE.Time.frame = frameTime;
    CORE.Input.Mouse.offset = (Vector2){ (float)-x, (float)-y };
    CORE.Input.Mouse.scale = (Vector2){ scale, scale };
    CORE.Input.Mouse.cursorOnScreen = hasMouse;
    TakeStandInInput(&standIn.keys, CORE.Input.Keyboard.currentKeyState, CORE.Input.Keyboard.previousKeyState, MAX_KEYBOARD_KEYS, hasKeys);
    TakeStandInInput(&standIn.buttons, CORE.Input.Mouse.currentButtonState, CORE.Input.Mouse.previousButtonState, MAX_MOUSE_BUTTONS, hasMouse);
    TakeStandInInput(&standIn.touches, CORE.Input.Touch.currentTouchState, CORE.Input.Touch.previousTouchState, MAX_TOUCH_POINTS, hasMouse);
    if (!hasKeys)
    {
        memset(CORE.Input.Keyboard.keyRepeatInFrame, 0, sizeof(CORE.Input.Keyboard.keyRepeatInFrame));
        CORE.Input.Keyboard.keyPressedQueueCount = 0;
        CORE.Input.Keyboard.charPressedQueueCount = 0;
    }
    standIn.previousPosition = CORE.Input.Mouse.previousPosition;
    if (!CORE.Input.Mouse.cursorLocked) standIn.lastFree = CORE.Input.Mouse.currentPosition;
    if (!hasMouse)
    {
        CORE.Input.Mouse.currentWheelMove = (Vector2){ 0.0f, 0.0f };
        CORE.Input.Mouse.previousPosition = CORE.Input.Mouse.currentPosition;
    }
    SetupViewport(width, height);
}

// After BeginWindowStandIn(), as someone plays from elsewhere, which counts even while another window is in use here
void FocusWindowStandIn(void)
{
    if (standIn.isOn) FLAG_CLEAR(CORE.Window.flags, FLAG_WINDOW_UNFOCUSED);
}

// Then for a mouse there instead of this computer's, in the game's own pixels. How far it moved is given too, as a locked one stays put
void PointWindowStandIn(float x, float y, float movedX, float movedY, float wheelX, float wheelY)
{
    if (!standIn.isOn || standIn.isPointed) return;
    const Vector2 scale = CORE.Input.Mouse.scale;
    const Vector2 to = { x/scale.x + (float)standIn.corner.x, y/scale.y + (float)standIn.corner.y };
    standIn.unpointed = CORE.Input.Mouse.currentPosition;
    CORE.Input.Mouse.previousPosition = (Vector2){ to.x - movedX/scale.x, to.y - movedY/scale.y };
    CORE.Input.Mouse.currentPosition = to;
    CORE.Input.Mouse.currentWheelMove = (Vector2){ wheelX, wheelY };
    CORE.Input.Mouse.cursorOnScreen = true;
    standIn.isPointed = true;
}

// Moves that one, as the game wants it somewhere else. False when it's this computer's own
bool MoveWindowStandInPointer(float x, float y)
{
    if (!standIn.isOn || !standIn.isPointed) return false;
    const Vector2 scale = CORE.Input.Mouse.scale;
    CORE.Input.Mouse.currentPosition = (Vector2){ x/scale.x + (float)standIn.corner.x, y/scale.y + (float)standIn.corner.y };
    return true;
}

// What's held down there, each frame that it is
void HoldWindowStandInButton(int button)
{
    if (!standIn.isOn || (button < 0) || (button >= MAX_MOUSE_BUTTONS)) return;
    CORE.Input.Mouse.currentButtonState[button] = 1;
    standIn.buttons.seen[button] = 1;
}

void HoldWindowStandInKey(int key, bool isRepeated)
{
    if (!standIn.isOn || (key <= 0) || (key >= MAX_KEYBOARD_KEYS)) return;
    const bool isNew = (CORE.Input.Keyboard.previousKeyState[key] == 0) && (CORE.Input.Keyboard.currentKeyState[key] == 0);
    CORE.Input.Keyboard.currentKeyState[key] = 1;
    standIn.keys.seen[key] = 1;
    if (isRepeated) CORE.Input.Keyboard.keyRepeatInFrame[key] = 1;
    if (isNew && (CORE.Input.Keyboard.keyPressedQueueCount < MAX_KEY_PRESSED_QUEUE))
    {
        CORE.Input.Keyboard.keyPressedQueue[CORE.Input.Keyboard.keyPressedQueueCount] = key;
        CORE.Input.Keyboard.keyPressedQueueCount++;
    }
}

void TypeIntoWindowStandIn(int letter)
{
    if (!standIn.isOn || (CORE.Input.Keyboard.charPressedQueueCount >= MAX_CHAR_PRESSED_QUEUE)) return;
    CORE.Input.Keyboard.charPressedQueue[CORE.Input.Keyboard.charPressedQueueCount] = letter;
    CORE.Input.Keyboard.charPressedQueueCount++;
}

void EndWindowStandIn(void)
{
    if (!standIn.isOn) return;
    rlDrawRenderBatchActive();
    standIn.isOn = false;
    if (standIn.isUnfocused) FLAG_SET(CORE.Window.flags, FLAG_WINDOW_UNFOCUSED);
    if (standIn.isPointed) CORE.Input.Mouse.currentPosition = standIn.unpointed;
    CORE.Window.screen = standIn.screen;
    CORE.Window.currentFbo = standIn.currentFbo;
    CORE.Window.screenScale = standIn.screenScale;
    CORE.Window.resizedLastFrame = standIn.resizedLastFrame;
    CORE.Time.frame = standIn.frame;
    memcpy(&CORE.Input.Keyboard, standIn.keyboard, sizeof(standIn.keyboard));
    CORE.Input.Mouse.offset = standIn.offset;
    CORE.Input.Mouse.scale = standIn.scale;
    CORE.Input.Mouse.currentWheelMove = standIn.currentWheelMove;
    CORE.Input.Mouse.previousPosition = standIn.previousPosition;
    if (CORE.Input.Mouse.cursorLocked) // For the rest of the window it stays put, as only the game is to see it move
    {
        CORE.Input.Mouse.currentPosition = standIn.lastFree;
        CORE.Input.Mouse.previousPosition = standIn.lastFree;
    }
    CORE.Input.Mouse.cursorOnScreen = standIn.cursorOnScreen;
    memcpy(CORE.Input.Mouse.currentButtonState, standIn.currentButtonState, MAX_MOUSE_BUTTONS);
    memcpy(CORE.Input.Mouse.previousButtonState, standIn.previousButtonState, MAX_MOUSE_BUTTONS);
    memcpy(CORE.Input.Touch.currentTouchState, standIn.currentTouchState, MAX_TOUCH_POINTS);
    memcpy(CORE.Input.Touch.previousTouchState, standIn.previousTouchState, MAX_TOUCH_POINTS);
    SetupViewport(standIn.render.width, standIn.render.height);
}

// From the window's own corner, or nothing while the whole window is in use
Vector2 GetWindowStandInCorner(void)
{
    if (!standIn.isOn) return (Vector2){ 0.0f, 0.0f };
    return (Vector2){ (float)standIn.corner.x, (float)standIn.corner.y };
}

float GetWindowStandInScale(void)
{
    return standIn.isOn? CORE.Input.Mouse.scale.x : 1.0f;
}

void KeepWindowOpen(void)
{
    CORE.Window.shouldClose = false;
}

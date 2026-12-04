#pragma once

#include <glm/glm.hpp>

enum class ButtonState
{
    NONE,
    PRESSED_THIS_FRAME,
    HELD,
    RELEASED_THIS_FRAME
};

enum class InputButton
{
    NONE,

    KEY_ESCAPE,

    KEY_Q,
    KEY_E,

    KEY_W,
    KEY_A,
    KEY_S,
    KEY_D,

    KEY_SPACE,

    MOUSE_0,
    MOUSE_1,

    INVALID,
};

struct GameInput
{
    glm::vec2 moveVector;
    ButtonState jump;

    glm::vec2 mouseVector;
    ButtonState mouse0, mouse1;
};

void InitializeInputSystem();
void HandleInputEvent(SDL_Event *event);
void HandleInputLifetime(); // Clears finished inputs and sets to None


GameInput Input();

// Getters
const bool IsButtonPressed(const InputButton button);
const bool IsButtonHeld(const InputButton button);
const bool IsButtonReleased(const InputButton button);

// Helpers
inline constexpr char *InputButtonToString(const InputButton button)
{
    switch(button)
    {
        case InputButton::KEY_ESCAPE: return "ESCAPE";

        case InputButton::KEY_E: return "E";
        case InputButton::KEY_Q: return "Q";

        case InputButton::KEY_W: return "W";
        case InputButton::KEY_A: return "A";
        case InputButton::KEY_S: return "S";
        case InputButton::KEY_D: return "D";

        case InputButton::KEY_SPACE: return "SPACE";
        
        case InputButton::MOUSE_0: return "MOUSE0";
        case InputButton::MOUSE_1: return "MOUSE1";

        case InputButton::NONE: return "NONE";
        default: return "INVALID";
    }
}

inline constexpr char *InputButtonStateToString(const ButtonState state)
{
    switch(state)
    {
        case ButtonState::PRESSED_THIS_FRAME: return "PRESSED";
        case ButtonState::HELD: return "HELD";
        case ButtonState::RELEASED_THIS_FRAME: return "RELEASED";
        default: return "NONE";
    }
}

inline constexpr InputButton SDLKeyToInputButton(const SDL_Keycode keycode)
{
    switch(keycode)
    {
        case SDLK_ESCAPE: return InputButton::KEY_ESCAPE;

        case SDLK_q: return InputButton::KEY_Q;
        case SDLK_e: return InputButton::KEY_E;

        case SDLK_w: return InputButton::KEY_W;
        case SDLK_a: return InputButton::KEY_A;
        case SDLK_s: return InputButton::KEY_S;
        case SDLK_d: return InputButton::KEY_D;

        case SDLK_SPACE: return InputButton::KEY_SPACE;

        default: return InputButton::INVALID;
    };
}

inline constexpr InputButton SDLMouseKeyToInputButton(const int index)
{
    switch(index)
    {
        case SDL_BUTTON_LEFT: return InputButton::MOUSE_0;
        case SDL_BUTTON_RIGHT: return InputButton::MOUSE_1;

        default: return InputButton::INVALID;
    }
}
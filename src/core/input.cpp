#include <SDL2/SDL.h>
#include <map>

#include "input.h"

std::map<const InputButton, ButtonState> inputMap;

void RegisterInput(const InputButton button)
{
    if (inputMap.count(button) > 0)
    {
        printf("[ERROR] \tINPUT: KEY \"%s\" already registed.\n", InputButtonToString(button));
    }

    inputMap[button] = ButtonState::NONE;
    printf("[LOG] \tINPUT: KEY [%s] successfully registed.\n", InputButtonToString(button));
}

void InitializeInputSystem()
{
    // register inputs
    RegisterInput(InputButton::KEY_ESCAPE);
    
    RegisterInput(InputButton::KEY_Q);
    RegisterInput(InputButton::KEY_E);
    
    RegisterInput(InputButton::KEY_W);
    RegisterInput(InputButton::KEY_S);
    RegisterInput(InputButton::KEY_A);
    RegisterInput(InputButton::KEY_D);
    RegisterInput(InputButton::KEY_SPACE);
    RegisterInput(InputButton::MOUSE_0);
    RegisterInput(InputButton::MOUSE_1);
}

void HandleInputEvent(SDL_Event *event)
{
    InputButton affectedButton;
    bool pressed;

    bool pickedUpEvent = false;
    // Keyboard Inputs
    if (event->type == SDL_KEYDOWN || event->type == SDL_KEYUP)
    {
        affectedButton = SDLKeyToInputButton(event->key.keysym.sym);
        if (event->type == SDL_KEYDOWN) pressed = true;

        if (event->type == SDL_KEYUP) pressed = false;

        pickedUpEvent = true;
    }

    // Mouse Buttons
    if (event->type == SDL_MOUSEBUTTONDOWN || event->type == SDL_MOUSEBUTTONUP) 
    { 
        affectedButton = SDLMouseKeyToInputButton(event->button.button);

        if (event->type == SDL_MOUSEBUTTONDOWN) pressed = true;

        if (event->type == SDL_MOUSEBUTTONUP) pressed = false;

        pickedUpEvent = true;
    }

    // ignore invalid inputs
    if (!pickedUpEvent || affectedButton == InputButton::INVALID) return;

    ButtonState *affectedButtonState = &inputMap[affectedButton];

    // ignore repeat held calls
    if (*affectedButtonState == ButtonState::HELD && pressed) return;

    // Initial Press
    if (*affectedButtonState == ButtonState::NONE && pressed) *affectedButtonState = ButtonState::PRESSED_THIS_FRAME;

    // Released
    if ((*affectedButtonState == ButtonState::PRESSED_THIS_FRAME || *affectedButtonState == ButtonState::HELD) && !pressed) *affectedButtonState = ButtonState::RELEASED_THIS_FRAME;

    printf("[LOG] INPUT: %s \t %s\n", InputButtonToString(affectedButton), InputButtonStateToString(*affectedButtonState));
}

void HandleInputLifetime()
{
    for(auto const &[key, val] : inputMap)
    {
        // Held
        if (val == ButtonState::PRESSED_THIS_FRAME) inputMap[key] = ButtonState::HELD;

        // Release
        if (val == ButtonState::RELEASED_THIS_FRAME) inputMap[key] = ButtonState::NONE;
    }
}

// Getters 
const bool IsButtonPressed(const InputButton button)
{
    if (inputMap.count(button) == 0)
    {
        printf("[ERROR] \tINPUT: KEY \"%s\" not registed.\n", InputButtonToString(button));
    }

    return inputMap[button] == ButtonState::PRESSED_THIS_FRAME;
}

const bool IsButtonHeld(const InputButton button)
{
    if (inputMap.count(button) == 0)
    {
        printf("[ERROR] \tINPUT: KEY \"%s\" not registed.\n", InputButtonToString(button));
    }

    return inputMap[button] == ButtonState::HELD || inputMap[button] == ButtonState::PRESSED_THIS_FRAME;
}

const bool IsButtonReleased(const InputButton button)
{
    if (inputMap.count(button) == 0)
    {
        printf("[ERROR] \tINPUT: KEY \"%s\" not registed.\n", InputButtonToString(button));
    }

    return inputMap[button] == ButtonState::RELEASED_THIS_FRAME;
}

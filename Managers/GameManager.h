#pragma once
#include <SFML/Graphics.hpp>
#include "Globals.h"

namespace ETG
{
    class TempObject;
    class GameManager
    {
    public:
        GameManager();
        ~GameManager();
        void Initialize();
        void ProcessEvents();

        [[nodiscard]] bool WindowHasFocus() const
        {
            return HasFocus;
        }

        static bool IsRunning()
        {
            return Globals::Window->isOpen();
        }

        void Update();
        void Draw();

    private:
        //NOTE: Game objects will be in here
        bool HasFocus = true;

        std::shared_ptr<TempObject> TempObject;

    public:
        //Hold only scene objects. Used for displaying details panel
        static sf::Event GameEvent;
    };
}

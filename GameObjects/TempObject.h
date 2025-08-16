// GameObjects/TempObject.h
#pragma once
#include "../Core/GameObjectBase.h"
#include <SFML/Window/Keyboard.hpp>

namespace ETG
{
    class TempObject : public GameObjectBase
    {
    public:
        TempObject();
        ~TempObject() override = default;

        void Initialize() override;
        void Update() override;
        // Draw() uses parent's implementation - no need to override

    private:
        float MoveSpeed = 200.f;
    };
}
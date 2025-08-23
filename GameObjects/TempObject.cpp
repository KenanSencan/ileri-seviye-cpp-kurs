// GameObjects/TempObject.cpp
#include "TempObject.h"
#include "../Managers/Globals.h"

ETG::TempObject::TempObject()
{
    ObjectName = "TempObject";

    IdleAnimation = Animation::CreateSpriteSheet(
        "Player/Spin",           
        "rogue_spin_001", 
        "png",                       
        0.08f                          
    );

    // Get the first frame as texture for the base class
    Texture = IdleAnimation.GetCurrentFrameAsTexture();

    TempObject::Initialize();
}

void ETG::TempObject::Initialize()
{
    // Set initial position at center
    Position = {0, 0};

    // The base class will handle origin calculation from texture size
    GameObjectBase::Initialize();
}

void ETG::TempObject::Update()
{
    // Update the animation
    IdleAnimation.Update();
    
    // Update the texture to the current animation frame
    Texture = IdleAnimation.GetCurrentFrameAsTexture();

    // Simple WASD movement using base class Position
    const float deltaMove = MoveSpeed * Globals::DeltaTime;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) Position.y -= deltaMove;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) Position.y += deltaMove;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) Position.x -= deltaMove;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) Position.x += deltaMove;
    
    // Simple rotation with Q/E using base class Rotation
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::E)) Rotation += 90.f * Globals::DeltaTime;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) Rotation -= 90.f * Globals::DeltaTime;

    // Call parent Update to compute draw properties
    GameObjectBase::Update();
}

// Draw() is handled by the parent class - no need to override!
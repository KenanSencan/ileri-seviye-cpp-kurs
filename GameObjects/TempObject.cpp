// GameObjects/TempObject.cpp
#include "TempObject.h"
#include "../Managers/Globals.h"

ETG::TempObject::TempObject()
{
    ObjectName = "TempObject";

    // Create a simple rectangle texture
    sf::RenderTexture renderTexture;
    renderTexture.create(100, 100);

    // Draw a red rectangle with white border
    sf::RectangleShape rect(sf::Vector2f(100, 100));
    rect.setFillColor(sf::Color::Red);
    rect.setOutlineColor(sf::Color::White);
    rect.setOutlineThickness(2);

    renderTexture.clear(sf::Color::Transparent);
    renderTexture.draw(rect);
    renderTexture.display();

    // Store the texture in the base class's Texture member
    Texture = std::make_shared<sf::Texture>(renderTexture.getTexture());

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

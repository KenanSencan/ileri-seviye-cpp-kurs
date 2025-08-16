#include <imgui-SFML.h>
#include <SFML/Window.hpp>
#include "GameManager.h"
#include "../GameObjects/TempObject.h"

sf::Event ETG::GameManager::GameEvent{};
using namespace ETG::Globals;

ETG::GameManager::~GameManager() = default;

ETG::GameManager::GameManager()
{
    Initialize();
}

void ETG::GameManager::Initialize()
{
    const auto VideoMode = sf::VideoMode::getDesktopMode();
    Window = std::make_shared<sf::RenderWindow>(sf::VideoMode(VideoMode.width / 1.2, VideoMode.height / 1.2), "asiri ileri seviye C++ projemiz");

    if (!Window || !Window->isOpen())
        throw std::runtime_error("Failed to create window");

    Window->requestFocus();
    Window->setVerticalSyncEnabled(false);
    Window->setFramerateLimit(Globals::FPS);

    Globals::Initialize(Window);


    //NOTE: Initialize all the game objects in here
    TempObject = std::make_shared<class TempObject>();
}

void ETG::GameManager::Update()
{
    //NOTE: Update all the game objects in here
    Globals::Update();
    TempObject->Update();
}

void ETG::GameManager::Draw()
{
    if (!HasFocus)
        return;

    Window->clear({0, 255, 255, 255});

    //NOTE: Draw the main game scene with Custom view. These draws will be drawn zoomed
    Window->setView(MainView);

    //NOTE: Normal Game objects wil be called Draw
    TempObject->Draw();


    //NOTE: Switch to the default (un-zoomed) view for overlays (UI). These draws will be drawn in screen coords.
    //NOTE: Which means, even though The view zoomed or moved, these draws will always stay persistent in initial given coords
    Window->setView(Window->getDefaultView());

    //UI elements will be called here 


    //Display the frame after everything is set to be drawn
    Window->display();
}

void ETG::GameManager::ProcessEvents()
{
    while (Window->pollEvent(GameEvent))
    {
        if (GameEvent.type == sf::Event::LostFocus)
            HasFocus = false;
        if (GameEvent.type == sf::Event::GainedFocus)
            HasFocus = true;
        if (GameEvent.type == sf::Event::Closed)
        {
            Font.reset();
            Window->close();
            return;
        }

        if (GameEvent.type == sf::Event::Resized)
        {
            // Update the global screen size
            ScreenSize = {GameEvent.size.width, GameEvent.size.height};
        }
    }
}

#include "Globals.h"
#include <filesystem>
#include <iostream>


namespace ETG::Globals
{
    void Initialize(const std::shared_ptr<sf::RenderWindow>& window)
    {
        Window = window;
        ScreenSize = window->getSize();

        //Load font
        const std::filesystem::path FullPath = "../../Resources/Fonts/SegoeUI.ttf";
        
        Font = std::make_unique<sf::Font>();
        if (!Font->loadFromFile(FullPath.generic_string()))
        {
            throw std::runtime_error("Failed to load font");
        }

        MainView = window->getDefaultView();
        MainView.setCenter(0.f, 0.f);
    }

    void Update()
    {
        //Counter starts the beginning in runtime and never stops
        ElapsedTimeSeconds = clock.getElapsedTime().asSeconds();

        ElapsedTimeClock = tickClock.restart();
        DeltaTime = ElapsedTimeClock.asSeconds();
        std::cout << DeltaTime << std::endl;
        FrameTick = DeltaTime;
    }

    void DrawSinglePixelAtLoc(const sf::Vector2f& Loc, const sf::Vector2i scale, const float rotation)
    {
        static sf::Texture tex;
        static bool isLoaded = false;
        if (!isLoaded)
        {
            sf::Image greenPixel;
            greenPixel.create(1, 1, sf::Color::Yellow);
            if (!tex.loadFromImage(greenPixel))
                throw std::runtime_error("Failed to load 1x1 texture");
            isLoaded = true;
        }

        // Set up the sprite with the 1x1 green texture
        //NOTE: Order of sprite setting should be Texture -> Origin -> Scale -> Position
        sf::Sprite frame;
        frame.setTexture(tex);
        frame.setOrigin(0.5f, 0.5f); // Center of 1x1 pixel
        frame.setScale(scale.x, scale.y);
        frame.setPosition(Loc); // Position it at the specified location
        frame.setRotation(rotation);

        Window->draw(frame);
    }
}

//Operator overloads
std::ostream& operator<<(std::ostream& lhs, const sf::Vector2<int>& rhs)
{
    return lhs << "X: " << rhs.x << " Y: " << rhs.y << std::endl;
}

std::ostream& operator<<(std::ostream& lhs, const sf::IntRect& rhs)
{
    return lhs << "Size: " << rhs.getSize()
        << "Height: " << rhs.height
        << " Width: " << rhs.width
        << " Top: " << rhs.top
        << " Left:" << rhs.left
        << std::endl << "Position: " << rhs.getPosition() << std::endl;
}

std::ostream& operator<<(std::ostream& lhs, const sf::FloatRect& rhs)
{
    return lhs << "Left: " << rhs.left
        << ", Top: " << rhs.top
        << ", Width: " << rhs.width
        << ", Height: " << rhs.height << " Size: " << std::endl;
}

std::ostream& operator<<(std::ostream& lhs, const sf::Vector2<float>& rhs)
{
    return lhs << "X: " << rhs.x << " Y: " << rhs.y << std::endl;
};

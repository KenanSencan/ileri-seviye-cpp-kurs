#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <filesystem>

namespace ETG::Globals
{
    //Elapsed time in every frame. 0.0166 is 60fps, 0.033 is 30fps
    inline float DeltaTime{};
    inline float FrameTick{};

    //Without any elapse, this will be the time in seconds since the start of the program
    inline float ElapsedTimeSeconds;
    inline sf::Time ElapsedTimeClock;

    inline sf::Clock clock;
    inline sf::Clock tickClock;
    static int FPS = 60;

    //window and rendering resources
    inline std::shared_ptr<sf::RenderWindow> Window = nullptr;
    inline std::unique_ptr<sf::Font> Font;
    inline sf::Vector2u ScreenSize;
    inline float DefaultScale = 1.0f;

    // For Zooming 
    inline sf::View MainView;

    //Initialize global variables
    void Initialize(const std::shared_ptr<sf::RenderWindow>& window);

    //Function to update elapsed time
    void Update();

    void DrawSinglePixelAtLoc(const sf::Vector2f& Loc, sf::Vector2i scale = {1, 1}, float rotation = 0);

    inline std::filesystem::path GetResourcesPath() {
        return std::filesystem::current_path().parent_path().parent_path() / "Resources";
    }
}

//Operator overloads
std::ostream& operator<<(std::ostream& lhs, const sf::Vector2<int>& rhs);
std::ostream& operator<<(std::ostream& lhs, const sf::IntRect& rhs);
std::ostream& operator<<(const std::ostream& lhs, const sf::Vector2<float>& rhs);
std::ostream& operator<<(std::ostream& lhs, const sf::FloatRect& rhs);

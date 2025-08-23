#pragma once
#include <SFML/Graphics/Texture.hpp>
#include <memory>
#include "../../Core/GameClass.h"

class Animation : public GameClass
{
private:
    int FrameX;
    int FrameY;
    float AnimTimeLeft{}; //Each Frame time to render
    int CurrentFrame = 0;
    std::vector<std::shared_ptr<sf::Texture>> TextureCache;
    bool IsOnLastFrame = false; // Track if we're paused on last frame

public:
    std::string AnimPathName;
    float FrameInterval{};
    sf::IntRect CurrRect;
    std::shared_ptr<sf::Texture> Texture;
    sf::Vector2f Origin;
    std::vector<sf::Rect<int>> FrameRects;
    bool IsValid = true;
    float flipX = 1.0f;
    bool Active = true;

    Animation(const std::shared_ptr<sf::Texture>& texture, float eachFrameDuration, int frameX, int frameY);

    ///Empty constructor. The point of this is let member Animation variables default constructed.
    ///So that I can easily initialize in Initialize() function instead of directly through constructor
    Animation() = default;

    //Decrement `AnimTimeLeft` If AnimTimeLeft is 0, increment CurrentFrame, restart CurrentFrame counter
    void Update();
    void Draw(const std::shared_ptr<sf::Texture>& texture, sf::Vector2f position, sf::Color color, float rotation, sf::Vector2f origin, sf::Vector2f scale, const float depth) const;

    /// Restart the animation. Set `CurrentFrame` = 0, `AnimTimeLeft` = `EachFrameSpeed`
    void Restart();
    std::shared_ptr<sf::Texture> GetCurrentFrameAsTexture();
    bool IsAnimationFinished() const;
    float GetTotalAnimationTime() const; //NOTE: If there are 5 frames and each frame interval is 0.1 then this will return (5 * 0.1 = 0.5)
    void PlayOnlyLastFrame(); //Jump to last frame and pause the animation there
    void StopPlayingLastFrame(); //Resume normal animation playback after stopping on the last frame
    bool IsPlayingLastFrame() const; //Check if the animation is paused on the last frame

    //Omit FileName's last number. If file's name is "SpriteSheet_001" Give "SpriteSheet_00"
    //There's no Y axis sprite sheet creation. Only X 
    static Animation CreateSpriteSheet(const std::string& RelativePath, const std::string& FileName, const std::string& Extension, float EachFrameDuration, bool IsSingleSprite = false);
};

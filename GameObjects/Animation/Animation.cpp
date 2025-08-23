#include "Animation.h"
#include <memory>
#include "../../Managers/Globals.h"

Animation::Animation(const std::shared_ptr<sf::Texture>& texture, const float eachFrameDuration,
                     const int frameX, const int frameY) :
    FrameX(frameX),
    FrameY(frameY),
    AnimTimeLeft(eachFrameDuration),
    FrameInterval(eachFrameDuration),
    Texture(texture)
{
}

void Animation::Update()
{
    if (!Active || !Texture || Texture->getSize().x == 0)
        throw std::runtime_error("Something is wrong");
    if (AnimTimeLeft > 9999999.0f || AnimTimeLeft < -1000)
        throw std::runtime_error("Animation Time is so big");

    //NOTE: Skip playing next frame if we only want to play the last frame
    if (IsOnLastFrame)
        return;

    AnimTimeLeft -= ETG::Globals::FrameTick;
    if (AnimTimeLeft <= 0)
    {
        CurrentFrame++;
        CurrentFrame = CurrentFrame >= FrameX ? 0 : CurrentFrame;
        AnimTimeLeft = FrameInterval;
    }

    CurrRect = FrameRects[CurrentFrame];
}

void Animation::Draw(const std::shared_ptr<sf::Texture>& texture, const sf::Vector2f position, const sf::Color color, const float rotation, const sf::Vector2f origin, const sf::Vector2f scale, const float depth) const
{
    if (!Active || !Texture)
        return;

    sf::Sprite frame;
    frame.setTexture(*Texture);
    frame.setTextureRect(FrameRects[CurrentFrame]);
    frame.setPosition(position);
    frame.setColor(color);
    frame.rotate(rotation);
    frame.setOrigin(origin);
    frame.setScale(scale);

    ETG::Globals::Window->draw(frame);
}

void Animation::Restart()
{
    CurrentFrame = 0;
    AnimTimeLeft = FrameInterval;
}

std::shared_ptr<sf::Texture> Animation::GetCurrentFrameAsTexture()
{
    if (!Texture || CurrentFrame >= FrameRects.size())
        return nullptr;

    // Resize to hold ALL frames at once
    if (TextureCache.size() < FrameRects.size())
        TextureCache.resize(FrameRects.size());

    // Create texture if needed
    if (!TextureCache[CurrentFrame])
    {
        const sf::IntRect& rect = FrameRects[CurrentFrame];
        sf::Image frameImage;
        frameImage.create(rect.width, rect.height);
        frameImage.copy(Texture->copyToImage(), 0, 0, rect);

        TextureCache[CurrentFrame] = std::make_shared<sf::Texture>();
        TextureCache[CurrentFrame]->loadFromImage(frameImage);
    }

    return TextureCache[CurrentFrame];
}

bool Animation::IsAnimationFinished() const
{
    return CurrentFrame == FrameX - 1;
}

float Animation::GetTotalAnimationTime() const
{
    return (float)FrameX * FrameInterval;
}

void Animation::PlayOnlyLastFrame()
{
    if (IsOnLastFrame)
        return;

    CurrentFrame = FrameX - 1;
    AnimTimeLeft = 9999999.0f;
    CurrRect = FrameRects[CurrentFrame];
    IsOnLastFrame = true;
}

void Animation::StopPlayingLastFrame()
{
    if (!IsOnLastFrame)
        return;

    AnimTimeLeft = FrameInterval; // Reset the animation timer
    IsOnLastFrame = false;
}

bool Animation::IsPlayingLastFrame() const
{
    return IsOnLastFrame;
}

Animation Animation::CreateSpriteSheet(const std::string& RelativePath, const std::string& FileName,
                                       const std::string& Extension, const float EachFrameDuration,
                                       bool IsSingleSprite)
{
    std::vector<sf::Image> images;
    std::vector<sf::IntRect> frameRects;
    int totalWidth = 0, maxHeight = 0;

    // Build base path
    std::filesystem::path basePath = ETG::Globals::GetResourcesPath() / RelativePath / FileName;
    std::string basePathStr = basePath.string();

    // Extract number pattern if exists (e.g., "sprite_001" -> "sprite_" and start from 1)
    std::string prefix = basePathStr;
    int startNum = 0;
    int digitCount = 0;

    // Find trailing digits and extract them
    size_t lastNonDigit = basePathStr.find_last_not_of("0123456789");
    if (lastNonDigit != std::string::npos && lastNonDigit < basePathStr.length() - 1)
    {
        //if valid and lastNonDigit subtracted things
        std::string numberPart = basePathStr.substr(lastNonDigit + 1);
        digitCount = numberPart.length();
        startNum = std::stoi(numberPart);
        prefix = basePathStr.substr(0, lastNonDigit + 1);
    }

    // Load images
    if (IsSingleSprite)
    {
        // Single sprite mode - just load one file
        std::string filePath = basePathStr + "." + Extension;
        if (!std::filesystem::exists(filePath))
            throw std::runtime_error("File not found: " + filePath);

        sf::Image img;
        if (!img.loadFromFile(filePath))
            throw std::runtime_error("Failed to load: " + filePath);
        images.push_back(img);
    }
    else
    {
        // Multi-sprite mode - load sequence
        for (int counter = startNum; ; counter++)
        {
            std::string filePath;

            if (digitCount > 0)
            {
                // Preserve leading zeros (e.g., 001, 002, 003)
                std::ostringstream oss;
                oss << prefix << std::setw(digitCount) << std::setfill('0') << counter << "." << Extension;
                filePath = oss.str();
            }
            else
            {
                // No number pattern found, append counter directly
                filePath = basePathStr + std::to_string(counter) + "." + Extension;
            }

            if (!std::filesystem::exists(filePath))
                break;

            sf::Image img;
            if (!img.loadFromFile(filePath))
                throw std::runtime_error("Failed to load: " + filePath);
            images.push_back(img);
        }
    }

    if (images.empty())
        throw std::runtime_error("No images found for: " + basePathStr);

    // Calculate dimensions
    for (const auto& img : images)
    {
        totalWidth += img.getSize().x;
        maxHeight = std::max(maxHeight, static_cast<int>(img.getSize().y));
    }

    // Create spritesheet
    sf::Image spritesheet;
    spritesheet.create(totalWidth, maxHeight, sf::Color::Transparent);

    // Copy images and create frame rectangles
    unsigned int xOffset = 0;
    for (const auto& img : images)
    {
        spritesheet.copy(img, xOffset, 0);
        frameRects.emplace_back(xOffset, 0, img.getSize().x, img.getSize().y);
        xOffset += img.getSize().x;
    }

    // Create texture and animation
    auto texture = std::make_shared<sf::Texture>();
    texture->loadFromImage(spritesheet);

    Animation anim(texture, EachFrameDuration, images.size(), 1);
    anim.FrameRects = frameRects;
    anim.AnimPathName = RelativePath + "/" + FileName;

    return anim;
}

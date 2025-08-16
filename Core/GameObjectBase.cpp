#include "GameObjectBase.h"
#include "../Managers/Globals.h"

ETG::GameObjectBase::GameObjectBase()
{
    GameObjectBase::Initialize();
}

ETG::GameObjectBase::~GameObjectBase()
{

}

void ETG::GameObjectBase::Initialize()
{
    if (Texture.get())
    {
        Origin.x = Texture->getSize().x / 2;
        Origin.y = Texture->getSize().y / 2;
    }
    ComputeDrawProperties();
}

void ETG::GameObjectBase::VisualizeOrigin() const
{
    if (DrawOriginPoint)
    {
        Globals::DrawSinglePixelAtLoc(DrawProps.Position, sf::Vector2i(5, 5), Rotation);
    }
}

void ETG::GameObjectBase::Draw()
{
    if (!IsVisible)
        return;
    VisualizeOrigin();

    // Draw the sprite using the computed draw properties
    if (!DrawProps.Texture)
        return;

    sf::Sprite frame;
    frame.setTexture(*DrawProps.Texture);
    frame.setScale(DrawProps.Scale);
    frame.setPosition(DrawProps.Position); // Position it at the specified location
    frame.setRotation(DrawProps.Rotation);
    frame.setOrigin(DrawProps.Origin);
    frame.setColor(DrawProps.Color);
    Globals::Window->draw(frame);
}

void ETG::GameObjectBase::Update()
{
    // Calculate the final drawing properties. The Base position modified from the source and relative pos given in the UI will be summed to form the final value before being drawn
    ComputeDrawProperties();
}

void ETG::GameObjectBase::ComputeDrawProperties()
{
    if (!Texture.get())
        return; // if texture is not valid just return

    DrawProps.Position = Position + RelativePos;
    DrawProps.Scale = {Scale.x * RelativeScale.x, Scale.y * RelativeScale.y};
    DrawProps.Rotation = Rotation + RelativeRotation;
    DrawProps.Origin = Origin + RelativeOrigin;
    DrawProps.Depth = Depth;
    DrawProps.Texture = Texture.get();
    DrawProps.Color = Color;
}

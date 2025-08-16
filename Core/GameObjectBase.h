#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>
#include <string>

#include "GameClass.h"

namespace ETG
{
    class GameObjectBase : public GameClass
    {
    public:
        struct DrawProperties
        {
            sf::Vector2f Position{0, 0};
            sf::Vector2f Scale{1, 1};
            sf::Vector2f Origin{0, 0};
            float Rotation{};
            float Depth{};
            sf::Color Color{sf::Color::White};
            sf::Texture* Texture = nullptr;
        };

        virtual void Initialize();
        virtual void Draw();
        virtual void Update();

    protected:
        // Push back every GameObject to the SceneObj during initialization.
        GameObjectBase();
        ~GameObjectBase() override;

        // Base position of GameObjects
        // Inherited Objects such as Gun's position will be attached to hand pos in tick. After the object manipulations are completed, the relative offsets needs given in UI needs to be applied
        // and result will be stored in FinalPos, FinalRot etc. Final properties will be drawn.
        sf::Vector2f Position{0, 0};
        sf::Vector2f Scale = {1, 1};
        float Rotation{};
        sf::Vector2f Origin{0.f, 0.f};
        sf::Color Color{sf::Color::White};
        float Depth{};

        // Destroy
        bool PendingDestroy = false;

    private:
        // Relative Offsets for GameObjects.
        sf::Vector2f RelativePos{0.f, 0.f};
        sf::Vector2f RelativeScale = {1, 1};
        float RelativeRotation{};
        sf::Vector2f RelativeOrigin{0.f, 0.f};
        
        // Contains the final drawing properties.
        DrawProperties DrawProps;

        // The typename without any increment
        std::string TypeName{};

    public:
        void ComputeDrawProperties();
        void VisualizeOrigin() const;

        GameObjectBase* Owner = nullptr;
        bool DrawBound = false;
        bool DrawOriginPoint = false;
        std::string ObjectName{"Default"};
        std::shared_ptr<sf::Texture> Texture;
        bool IsVisible{true}; // For now I will only use this for Passive and Active item pick up.

        // Only the drawing code (or renderer) is expected to use these values.
        [[nodiscard]] const DrawProperties& GetDrawProperties() const { return DrawProps; }
        [[nodiscard]] std::string& GetObjectName() { return ObjectName; }
        [[nodiscard]] const std::string& GetTypeName() const { return TypeName; }
        [[nodiscard]] const GameObjectBase* GetOwner() const { return Owner; }

        [[nodiscard]] const sf::Vector2f& GetPosition() const { return Position; }
        [[nodiscard]] float GetRotation() const { return Rotation; }
        [[nodiscard]] const sf::Vector2f& GetScale() const { return Scale; }
        [[nodiscard]] const sf::Vector2f& GetOrigin() const { return Origin; }
        [[nodiscard]] const sf::Color& GetColor() const { return Color; }

        [[nodiscard]] const sf::Vector2f& GetRelativePosition() const { return RelativePos; }
        [[nodiscard]] const sf::Vector2f& GetRelativeScale() const { return RelativeScale; }
        [[nodiscard]] const sf::Vector2f& GetRelativeOrigin() const { return RelativeOrigin; }

        void SetPosition(const sf::Vector2f& Position) { this->Position = Position; }
        void SetRotation(const float& rotation) { this->Rotation = rotation; }
        void SetScale(const sf::Vector2f& Scale) { this->Scale = Scale; }
        void SetOrigin(const sf::Vector2f& Origin) { this->Origin = Origin; }
        void SetColor(const sf::Color& color) { this->Color = color; }

        // Mark this object to be destroyed
        virtual void MarkForDestroy() { PendingDestroy = true; }
        [[nodiscard]] bool IsPendingDestroy() const { return PendingDestroy; }
    };
} 

module;
#include <SFML/Graphics.hpp>

export module SfmlRenderer;

import Renderer;

export class SfmlRenderer final : public Renderer
{
    sf::RenderWindow& window;
    sf::Font font;
    float worldCameraOffset{};
    float horizontalCameraOffset{};

public:
    explicit SfmlRenderer(sf::RenderWindow& window);

    void Clear(Color color) override;
    void DrawRectangle(Rectangle rectangle, Color color) override;
    void DrawCircle(Vector2 center, float radius, Color color) override;
    void DrawText(
        std::string_view text,
        Vector2 position,
        unsigned int characterSize,
        Color color) override;
    TextSize MeasureText(std::string_view text, unsigned int characterSize) override;
    void RenderFlashText(
        std::string_view text,
        float elapsedSeconds,
        float durationSeconds,
        float flashIntervalSeconds,
        Vector2 position,
        unsigned int characterSize,
        Color color) override;
    void RenderBar(
        float completion,
        Color color,
        std::string_view label,
        Vector2 position,
        float width = 160.f,
        float height = 12.f) override;
    void SetWorldCameraOffset(float verticalOffset, float horizontalOffset = 0.f) override;
    void Display() override;
};

module Backdrop;

import std;

namespace
{
    constexpr Color normalBackgroundColor{135, 206, 235};
    constexpr Color bonusBackgroundColor{234, 109, 129};
}

Color Backdrop::GetBackgroundColor(const bool isBonusLevel)
{
    return isBonusLevel ? bonusBackgroundColor : normalBackgroundColor;
}

void Backdrop::DrawBeanstalk(
    Renderer& renderer,
    const float windowWidth,
    const float windowHeight,
    const float cameraOffset)
{
    constexpr float stalkSpacing = 12.f;
    constexpr float leafSpacing = 120.f;
    constexpr Color stalkColor{76, 125, 62};
    constexpr Color stalkHighlight{105, 154, 76};
    constexpr Color leafColor{74, 151, 77};
    constexpr Color leafHighlight{105, 174, 88};

    const auto stalkX = [windowWidth](const float y)
    {
        return windowWidth / 2.f + std::sin(y * 0.006f) * windowWidth * 0.18f;
    };

    for (float screenY = -stalkSpacing; screenY < windowHeight + stalkSpacing;
         screenY += stalkSpacing)
    {
        const float worldY = screenY - cameraOffset;
        const Vector2 center{stalkX(worldY), worldY};
        renderer.DrawCircle(center, 13.f, stalkColor);
        renderer.DrawCircle({center.x - 3.f, center.y}, 8.f, stalkHighlight);
    }

    const float firstLeafY =
        std::ceil((-cameraOffset - leafSpacing) / leafSpacing) * leafSpacing;
    for (float worldY = firstLeafY;
         worldY < windowHeight - cameraOffset + leafSpacing;
         worldY += leafSpacing)
    {
        const float centerX = stalkX(worldY);
        const float side = static_cast<int>(std::floor(worldY / leafSpacing)) % 2 == 0
            ? -1.f
            : 1.f;
        const float branchY = worldY + 8.f;
        renderer.DrawRectangle(
            {{std::min(centerX, centerX + side * 42.f), branchY - 2.f}, {42.f, 4.f}},
            stalkColor);

        const Vector2 leafCenter{centerX + side * 48.f, worldY};
        renderer.DrawCircle({leafCenter.x, leafCenter.y - 12.f}, 17.f, leafColor);
        renderer.DrawCircle({leafCenter.x + side * 13.f, leafCenter.y}, 19.f, leafColor);
        renderer.DrawCircle({leafCenter.x, leafCenter.y + 12.f}, 16.f, leafHighlight);
    }
}

void Backdrop::DrawRainbow(
    Renderer& renderer,
    const float windowWidth,
    const float windowHeight,
    const float horizontalCameraOffset)
{
    constexpr float bandThickness = 30.f;
    const float outerRadius = windowWidth * 0.68f;
    const float spacing = windowWidth;
    const float firstCenterX =
        std::floor((horizontalCameraOffset - outerRadius - spacing / 2.f) / spacing) *
            spacing +
        spacing / 2.f;

    for (float centerX = firstCenterX;
         centerX < horizontalCameraOffset + windowWidth + outerRadius;
         centerX += spacing)
    {
        constexpr Color rainbowColors[]{
            {235, 75, 75},
            {245, 153, 66},
            {247, 215, 91},
            {91, 190, 112},
            {84, 157, 224},
            {117, 105, 204},
            {183, 105, 196}
        };
        const Vector2 center{centerX, windowHeight + 40.f};

        for (std::size_t index = 0; index < std::size(rainbowColors); ++index)
        {
            renderer.DrawCircle(
                center,
                outerRadius - static_cast<float>(index) * bandThickness,
                rainbowColors[index]);
        }

        renderer.DrawCircle(
            center,
            outerRadius - static_cast<float>(std::size(rainbowColors)) * bandThickness,
            bonusBackgroundColor);
    }
}

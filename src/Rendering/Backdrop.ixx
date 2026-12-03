export module Backdrop;

import Renderer;

/// Draws the backgrounds used by the normal and bonus levels.
export class Backdrop final
{
public:
    /// Returns the clear color for the normal or bonus-level background.
    static Color GetBackgroundColor(bool isBonusLevel);

    /// Draws the beanstalk background relative to the vertical camera offset.
    static void DrawBeanstalk(
        Renderer& renderer,
        float windowWidth,
        float windowHeight,
        float cameraOffset);

    /// Draws the repeating rainbow background relative to the horizontal camera offset.
    static void DrawRainbow(
        Renderer& renderer,
        float windowWidth,
        float windowHeight,
        float horizontalCameraOffset);
};

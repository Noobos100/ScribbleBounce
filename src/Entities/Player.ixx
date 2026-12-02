module;
export module Player;

import Renderer;
import Input;

export class Player
{
    Vector2 position;
    Vector2 size{40.f, 50.f};
    float speed;
    float minimumX;
    float maximumX;
    float verticalVelocity;
    float horizontalKnockbackVelocity{};
    float temporaryInvincibilityRemaining{};
    float jumpBoostRemaining{};
    float jumpBoostDuration{};
    float anvilRemaining{};
    float anvilDuration{};
    bool isDead{};

    public:
        Player(float windowWidth, float startPlatformTop);

        void update(float deltaTime, InputState input = {});
        void Draw(Renderer& renderer) const;
        Vector2 GetPosition() const;
        Rectangle GetBounds() const;
        void SetHorizontalMovementBounds(float minimumX, float maximumX);
        bool IsFalling() const;
        bool IsDead() const;
        bool IsInvincible() const;
        float GetJumpBoostRemaining() const;
        float GetJumpBoostDuration() const;
        float GetAnvilRemaining() const;
        float GetAnvilDuration() const;
        void LandOn(float platformTop, bool anvilHeld = false);
        void Kill();
        void RespawnOnPlatform(float platformCenterX, float platformTop);
        /// Grants two seconds of temporary enemy immunity and blinking.
        void StartTemporaryInvincibility();
        /// Activates a timed increase to bounce height.
        void StartJumpBoost(float durationSeconds);
        /// Copies the timed boost when leaving the bonus level.
        void SetJumpBoostTimer(float remainingTime, float durationSeconds);
        /// Activates a timed effect that suppresses automatic bounces while Space is held.
        void StartAnvil(float durationSeconds);
        /// Copies the timed anvil effect when leaving the bonus level.
        void SetAnvilTimer(float remainingTime, float durationSeconds);
        /// Applies a horizontal impulse away from a colliding enemy.
        void ApplyHorizontalKnockback(float direction);
};

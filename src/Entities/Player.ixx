module;
export module Player;

import Renderer;
import Input;
import StatusEffects;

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
    float invincibilityColorElapsed{};
    StatusEffects statusEffects;
    bool isRed{};
    bool isDead{};

    public:
        Player(float windowWidth, float startPlatformTop);

        void update(float deltaTime, const InputState& input = {});
        void Draw(Renderer& renderer) const;
        Vector2 GetPosition() const;
        Rectangle GetBounds() const;
        void SetHorizontalMovementBounds(float minimumX, float maximumX);
        void SetRed(bool red);
        bool IsFalling() const;
        bool IsDead() const;
        bool IsInvincible() const;
        StatusEffects& GetStatusEffects();
        const StatusEffects& GetStatusEffects() const;
        void LandOn(float platformTop, bool anvilHeld = false);
        void Kill();
        void RespawnOnPlatform(float platformCenterX, float platformTop);
        /// Grants two seconds of temporary enemy immunity and blinking.
        void StartTemporaryInvincibility();
        /// Applies a horizontal impulse away from a colliding enemy.
        void ApplyHorizontalKnockback(float direction);
};

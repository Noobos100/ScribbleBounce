module;
#include <SFML/Graphics.hpp>

module Player;

import std;

namespace
{
    // Accélération verticale vers le bas, en unités du monde par seconde carrée.
    constexpr float gravity = 1800.f;
    // Vitesse verticale initiale vers le haut lors d'un rebond, en unités par seconde.
    constexpr float jumpSpeed = 900.f;
    constexpr float horizontalKnockbackSpeed = 700.f;
    constexpr float horizontalKnockbackDamping = 3.5f;
    constexpr float temporaryInvincibilityDuration = 2.f;
    constexpr float temporaryInvincibilityBlinkInterval = 0.1f;
    constexpr float jumpBoostSpeed = 1200.f;

    Color GetInvincibilityColor(const float elapsedSeconds)
    {
        constexpr std::array colors{
            Color{255, 0, 0},
            Color{255, 255, 0},
            Color{0, 255, 0},
            Color{0, 255, 255},
            Color{0, 0, 255},
            Color{255, 0, 255}
        };
        const float phase = std::fmod(elapsedSeconds * 12.f, static_cast<float>(colors.size()));
        const auto colorIndex = static_cast<std::size_t>(phase);
        const auto nextColorIndex = (colorIndex + 1) % colors.size();
        const float blend = phase - static_cast<float>(colorIndex);
        const auto& from = colors[colorIndex];
        const auto& to = colors[nextColorIndex];

        return {
            static_cast<std::uint8_t>(std::lerp(static_cast<float>(from.red), static_cast<float>(to.red), blend)),
            static_cast<std::uint8_t>(std::lerp(static_cast<float>(from.green), static_cast<float>(to.green), blend)),
            static_cast<std::uint8_t>(std::lerp(static_cast<float>(from.blue), static_cast<float>(to.blue), blend))
        };
    }
}

/**
 * @param windowWidth Largeur de la fenêtre en unités du monde, utilisée pour limiter
 *                    le déplacement horizontal.
 * @param startPlatformTop Coordonnée verticale du haut de la plateforme de départ.
 */
Player::Player(const float windowWidth, const float startPlatformTop)
    : speed(300.f),
      minimumX(0.f),
      maximumX(windowWidth),
      verticalVelocity(0.f)
{
    position = {
        windowWidth / 2.f - size.x / 2.f,
        startPlatformTop - size.y
    };
}

/**
 * @param deltaTime Temps écoulé depuis la mise à jour précédente, en secondes.
 */
void Player::update(const float deltaTime, const InputState input)
{
    temporaryInvincibilityRemaining =
        std::max(0.f, temporaryInvincibilityRemaining - deltaTime);
    invincibilityColorElapsed =
        std::fmod(invincibilityColorElapsed + deltaTime, 4.f);
    statusEffects.Update(deltaTime, input.anvilHeld);

    const float movement = input.horizontalMovement * speed;

    verticalVelocity += gravity * deltaTime;
    position.x += (movement + horizontalKnockbackVelocity) * deltaTime;
    position.y += verticalVelocity * deltaTime;
    horizontalKnockbackVelocity *= std::exp(-horizontalKnockbackDamping * deltaTime);

    if (position.x < minimumX)
    {
        position.x = minimumX;
        if (horizontalKnockbackVelocity < 0.f)
            horizontalKnockbackVelocity = 0.f;
    }

    if (position.x + size.x > maximumX)
    {
        position.x = maximumX - size.x;
        if (horizontalKnockbackVelocity > 0.f)
            horizontalKnockbackVelocity = 0.f;
    }
}

/**
 * @param renderer Fenêtre SFML dans laquelle dessiner le joueur.
 */
void Player::Draw(Renderer& renderer) const
{
    const bool starInvincibility =
        statusEffects.IsActive(StatusEffect::Invincibility);
    if (!starInvincibility &&
        temporaryInvincibilityRemaining > 0.f &&
        static_cast<int>(temporaryInvincibilityRemaining / temporaryInvincibilityBlinkInterval) % 2 != 0)
    {
        return;
    }

    const Color color = isRed
        ? Color{255, 0, 0}
        : starInvincibility
            ? GetInvincibilityColor(invincibilityColorElapsed)
            : Color{0, 255, 0};
    renderer.DrawRectangle(GetBounds(), color);
}

Vector2 Player::GetPosition() const
{
    return position;
}

Rectangle Player::GetBounds() const
{
    return {position, size};
}

void Player::SetHorizontalMovementBounds(
    const float minimumX,
    const float maximumX)
{
    this->minimumX = minimumX;
    this->maximumX = std::max(maximumX, minimumX + size.x);
    position.x = std::clamp(position.x, minimumX, this->maximumX - size.x);
}

bool Player::IsFalling() const
{
    return verticalVelocity > 0.f;
}

bool Player::IsDead() const
{
    return isDead;
}

bool Player::IsInvincible() const
{
    return temporaryInvincibilityRemaining > 0.f ||
        statusEffects.IsActive(StatusEffect::Invincibility);
}

void Player::SetRed(const bool red)
{
    isRed = red;
}

StatusEffects& Player::GetStatusEffects()
{
    return statusEffects;
}

const StatusEffects& Player::GetStatusEffects() const
{
    return statusEffects;
}

/**
 * @param platformTop Coordonnée verticale du haut de la plateforme sur laquelle le joueur
 *                    vient d'atterrir.
 */
void Player::LandOn(const float platformTop, const bool anvilHeld)
{
    position.y = platformTop - size.y;
    if (statusEffects.ShouldSuppressJump(anvilHeld))
    {
        verticalVelocity = 0.f;
        return;
    }

    verticalVelocity = -statusEffects.GetJumpSpeed(jumpSpeed, jumpBoostSpeed);
}

void Player::Kill()
{
    isDead = true;
    verticalVelocity = std::max(verticalVelocity, 0.f);
    horizontalKnockbackVelocity = 0.f;
}

void Player::RespawnOnPlatform(const float platformCenterX, const float platformTop)
{
    position = {
        platformCenterX - size.x / 2.f,
        platformTop - size.y
    };
    verticalVelocity = -jumpSpeed;
    horizontalKnockbackVelocity = 0.f;
    temporaryInvincibilityRemaining = 0.f;
    isDead = false;
}

void Player::StartTemporaryInvincibility()
{
    temporaryInvincibilityRemaining = temporaryInvincibilityDuration;
}

void Player::ApplyHorizontalKnockback(const float direction)
{
    if (isDead)
        return;

    horizontalKnockbackVelocity =
        direction < 0.f ? -horizontalKnockbackSpeed : horizontalKnockbackSpeed;
}

module;
#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>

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
    constexpr float invincibilityBlinkInterval = 0.1f;
    constexpr float jumpBoostSpeed = 1200.f;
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
void Player::update(const float deltaTime)
{
    temporaryInvincibilityRemaining =
        std::max(0.f, temporaryInvincibilityRemaining - deltaTime);
    jumpBoostRemaining = std::max(0.f, jumpBoostRemaining - deltaTime);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        anvilRemaining = std::max(0.f, anvilRemaining - deltaTime);

    float movement = 0.f;

    if (!isDead)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            movement -= speed;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            movement += speed;
    }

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
    if (IsInvincible() &&
        static_cast<int>(temporaryInvincibilityRemaining / invincibilityBlinkInterval) % 2 != 0)
    {
        return;
    }

    renderer.DrawRectangle(GetBounds(), {0, 255, 0});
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
    return temporaryInvincibilityRemaining > 0.f;
}

float Player::GetJumpBoostRemaining() const
{
    return jumpBoostRemaining;
}

float Player::GetJumpBoostDuration() const
{
    return jumpBoostDuration;
}

float Player::GetAnvilRemaining() const
{
    return anvilRemaining;
}

float Player::GetAnvilDuration() const
{
    return anvilDuration;
}

/**
 * @param platformTop Coordonnée verticale du haut de la plateforme sur laquelle le joueur
 *                    vient d'atterrir.
 */
void Player::LandOn(const float platformTop)
{
    position.y = platformTop - size.y;
    if (anvilRemaining > 0.f &&
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        verticalVelocity = 0.f;
        return;
    }

    verticalVelocity = -(jumpBoostRemaining > 0.f ? jumpBoostSpeed : jumpSpeed);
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

void Player::StartJumpBoost(const float durationSeconds)
{
    jumpBoostDuration = durationSeconds;
    jumpBoostRemaining = durationSeconds;
}

void Player::SetJumpBoostTimer(
    const float remainingTime,
    const float durationSeconds)
{
    jumpBoostDuration = durationSeconds;
    jumpBoostRemaining = std::clamp(remainingTime, 0.f, durationSeconds);
}

void Player::StartAnvil(const float durationSeconds)
{
    anvilDuration = durationSeconds;
    anvilRemaining = durationSeconds;
}

void Player::SetAnvilTimer(
    const float remainingTime,
    const float durationSeconds)
{
    anvilDuration = durationSeconds;
    anvilRemaining = std::clamp(remainingTime, 0.f, durationSeconds);
}

void Player::ApplyHorizontalKnockback(const float direction)
{
    if (isDead)
        return;

    horizontalKnockbackVelocity =
        direction < 0.f ? -horizontalKnockbackSpeed : horizontalKnockbackSpeed;
}

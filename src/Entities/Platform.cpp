module;
module Platform;

import std;
import Door;

namespace
{
class HorizontalPlatformMovement final : public PlatformMovement
{
    float velocity{};
    float minimumX{};
    float maximumX{};

public:
    std::unique_ptr<PlatformMovement> Clone() const override
    {
        return std::make_unique<HorizontalPlatformMovement>(*this);
    }

    void Update(
        Rectangle& bounds,
        std::optional<Door>& door,
        const float deltaTime) override
    {
        if (velocity == 0.f)
            return;

        const float previousX = bounds.position.x;
        bounds.position.x += velocity * deltaTime;
        while (bounds.position.x < minimumX || bounds.position.x > maximumX)
        {
            if (bounds.position.x < minimumX)
            {
                bounds.position.x = minimumX + (minimumX - bounds.position.x);
                velocity = std::abs(velocity);
            }
            else
            {
                bounds.position.x = maximumX - (bounds.position.x - maximumX);
                velocity = -std::abs(velocity);
            }
        }

        if (door)
            door->MoveHorizontally(bounds.position.x - previousX);
    }

    bool IsMoving() const override
    {
        return velocity != 0.f;
    }

    bool IsHorizontal() const override
    {
        return true;
    }

    void StartHorizontalMovement(
        const float minimumX,
        const float maximumX,
        const float speed) override
    {
        if (minimumX >= maximumX || speed == 0.f)
            return;

        this->minimumX = minimumX;
        this->maximumX = maximumX;
        velocity = speed;
    }
};

class VerticalPlatformMovement final : public PlatformMovement
{
    float velocity{};
    float minimumY{};
    float maximumY{};

public:
    std::unique_ptr<PlatformMovement> Clone() const override
    {
        return std::make_unique<VerticalPlatformMovement>(*this);
    }

    void Update(
        Rectangle& bounds,
        std::optional<Door>& door,
        const float deltaTime) override
    {
        if (velocity == 0.f)
            return;

        const float previousY = bounds.position.y;
        bounds.position.y += velocity * deltaTime;
        while (bounds.position.y < minimumY || bounds.position.y > maximumY)
        {
            if (bounds.position.y < minimumY)
            {
                bounds.position.y = minimumY + (minimumY - bounds.position.y);
                velocity = std::abs(velocity);
            }
            else
            {
                bounds.position.y = maximumY - (bounds.position.y - maximumY);
                velocity = -std::abs(velocity);
            }
        }

        if (door)
            door->MoveVertically(bounds.position.y - previousY);
    }

    bool IsMoving() const override
    {
        return velocity != 0.f;
    }

    bool IsHorizontal() const override
    {
        return false;
    }

    void StartVerticalMovement(
        const float minimumY,
        const float maximumY,
        const float speed) override
    {
        if (minimumY >= maximumY || speed == 0.f)
            return;

        this->minimumY = minimumY;
        this->maximumY = maximumY;
        velocity = speed;
    }
};
}

void PlatformMovement::StartHorizontalMovement(
    [[maybe_unused]] const float minimumX,
    [[maybe_unused]] const float maximumX,
    [[maybe_unused]] const float speed)
{
}

void PlatformMovement::StartVerticalMovement(
    [[maybe_unused]] const float minimumY,
    [[maybe_unused]] const float maximumY,
    [[maybe_unused]] const float speed)
{
}

Platform::Platform(const float x, const float y, const float width, const float height)
    : bounds{{x, y}, {width, height}},
      previousBounds(bounds)
{
}

Platform::Platform(
    const float x,
    const float y,
    const float width,
    const float height,
    const bool horizontalMovementEligible)
    : Platform(x, y, width, height)
{
    if (horizontalMovementEligible)
        movement = std::make_unique<HorizontalPlatformMovement>();
}

Platform::Platform(const Platform& other)
    : bounds(other.bounds),
      previousBounds(other.previousBounds),
      movement(other.movement ? other.movement->Clone() : nullptr),
      door(other.door)
{
}

Platform& Platform::operator=(const Platform& other)
{
    if (this == &other)
        return *this;

    bounds = other.bounds;
    previousBounds = other.previousBounds;
    movement = other.movement ? other.movement->Clone() : nullptr;
    door = other.door;
    return *this;
}

void Platform::Draw(Renderer& renderer) const
{
    renderer.DrawRectangle(bounds, {6, 62, 41});
    if (door)
        door->Draw(renderer);
}

Rectangle Platform::GetBounds() const
{
    return bounds;
}

Rectangle Platform::GetPreviousBounds() const
{
    return previousBounds;
}

bool Platform::IsHorizontalMovementEligible() const
{
    return movement && movement->IsHorizontal();
}

bool Platform::IsMoving() const
{
    return movement && movement->IsMoving();
}

void Platform::AddDoor()
{
    constexpr float doorRadius = 12.f;
    door.emplace(
        Vector2{
            .x = bounds.position.x + bounds.size.x / 2.f,
            .y = bounds.position.y - doorRadius
        },
        doorRadius);
}

void Platform::RemoveDoor()
{
    door.reset();
}

bool Platform::TouchesDoor(const Rectangle rectangle) const
{
    return door && door->Intersects(rectangle);
}

void Platform::StartHorizontalMovement(
    const float minimumX,
    const float maximumX,
    const float speed) const
{
    if (movement)
        movement->StartHorizontalMovement(minimumX, maximumX, speed);
}

void Platform::StartVerticalMovement(
    const float minimumY,
    const float maximumY,
    const float speed)
{
    if (!movement)
        movement = std::make_unique<VerticalPlatformMovement>();
    movement->StartVerticalMovement(minimumY, maximumY, speed);
}

void Platform::Update(const float deltaTime)
{
    previousBounds = bounds;
    if (movement)
        movement->Update(bounds, door, deltaTime);
}

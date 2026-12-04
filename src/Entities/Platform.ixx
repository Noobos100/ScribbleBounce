module;
export module Platform;

import std;
import Renderer;
import Door;

export class PlatformMovement
{
public:
    virtual ~PlatformMovement() = default;

    virtual std::unique_ptr<PlatformMovement> Clone() const = 0;
    virtual void Update(Rectangle& bounds, std::optional<Door>& door, float deltaTime) = 0;
    virtual bool IsMoving() const = 0;
    virtual bool IsHorizontal() const = 0;
    virtual void StartHorizontalMovement(float minimumX, float maximumX, float speed);
    virtual void StartVerticalMovement(float minimumY, float maximumY, float speed);
};

export class Platform
{
    Rectangle bounds;
    Rectangle previousBounds;
    std::unique_ptr<PlatformMovement> movement;
    std::optional<Door> door;

public:
    Platform(float x, float y, float width, float height);
    Platform(float x, float y, float width, float height, bool horizontalMovementEligible);
    Platform(const Platform& other);
    Platform& operator=(const Platform& other);
    Platform(Platform&& other) noexcept = default;
    Platform& operator=(Platform&& other) noexcept = default;

    void Draw(Renderer& renderer) const;
    Rectangle GetBounds() const;
    Rectangle GetPreviousBounds() const;
    bool IsHorizontalMovementEligible() const;
    bool IsMoving() const;
    void AddDoor();
    void RemoveDoor();
    bool TouchesDoor(Rectangle rectangle) const;
    void StartHorizontalMovement(float minimumX, float maximumX, float speed) const;
    void StartVerticalMovement(float minimumY, float maximumY, float speed);
    void Update(float deltaTime);
};

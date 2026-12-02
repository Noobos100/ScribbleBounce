module;
export module StatusEffects;

import std;

export enum class StatusEffect
{
    JumpBoost,
    Anvil,
    Invincibility
};

export class StatusEffects
{
    struct TimedEffect
    {
        float remaining{};
        float duration{};
    };

    std::array<TimedEffect, 3> effects{};

    std::size_t GetIndex(StatusEffect effect) const;

public:
    void Clear();
    void Update(float deltaTime, bool anvilHeld);
    void Activate(StatusEffect effect, float durationSeconds);
    void SetTimer(StatusEffect effect, float remainingTime, float durationSeconds);
    float GetRemaining(StatusEffect effect) const;
    float GetDuration(StatusEffect effect) const;
    bool IsActive(StatusEffect effect) const;
    bool ShouldSuppressJump(bool anvilHeld) const;
    float GetJumpSpeed(float normalSpeed, float boostedSpeed) const;
};

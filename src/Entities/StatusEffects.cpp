module;
module StatusEffects;

import std;

std::size_t StatusEffects::GetIndex(const StatusEffect effect) const
{
    const auto index = static_cast<std::size_t>(effect);
    if (index >= effects.size())
        throw std::invalid_argument("Unknown status effect.");
    return index;
}

void StatusEffects::Clear()
{
    effects = {};
}

void StatusEffects::Update(const float deltaTime, const bool anvilHeld)
{
    auto& jumpBoost = effects[GetIndex(StatusEffect::JumpBoost)];
    jumpBoost.remaining = std::max(0.f, jumpBoost.remaining - deltaTime);
    auto& invincibility = effects[GetIndex(StatusEffect::Invincibility)];
    invincibility.remaining = std::max(0.f, invincibility.remaining - deltaTime);

    if (anvilHeld)
    {
        auto& anvil = effects[GetIndex(StatusEffect::Anvil)];
        anvil.remaining = std::max(0.f, anvil.remaining - deltaTime);
    }
}

void StatusEffects::Activate(const StatusEffect effect, const float durationSeconds)
{
    auto& timedEffect = effects[GetIndex(effect)];
    timedEffect.duration = durationSeconds;
    timedEffect.remaining = durationSeconds;
}

void StatusEffects::SetTimer(
    const StatusEffect effect,
    const float remainingTime,
    const float durationSeconds)
{
    auto& timedEffect = effects[GetIndex(effect)];
    timedEffect.duration = durationSeconds;
    timedEffect.remaining = std::clamp(remainingTime, 0.f, durationSeconds);
}

float StatusEffects::GetRemaining(const StatusEffect effect) const
{
    return effects[GetIndex(effect)].remaining;
}

float StatusEffects::GetDuration(const StatusEffect effect) const
{
    return effects[GetIndex(effect)].duration;
}

bool StatusEffects::IsActive(const StatusEffect effect) const
{
    return GetRemaining(effect) > 0.f;
}

bool StatusEffects::ShouldSuppressJump(const bool anvilHeld) const
{
    return anvilHeld && IsActive(StatusEffect::Anvil);
}

float StatusEffects::GetJumpSpeed(
    const float normalSpeed,
    const float boostedSpeed) const
{
    return IsActive(StatusEffect::JumpBoost) ? boostedSpeed : normalSpeed;
}

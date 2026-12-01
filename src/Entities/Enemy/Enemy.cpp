module Enemy;

bool Enemy::IsLethal() const
{
    return false;
}

bool Enemy::HasHitPlayer() const
{
    return hasHitPlayer;
}

void Enemy::MarkHitPlayer()
{
    hasHitPlayer = true;
}

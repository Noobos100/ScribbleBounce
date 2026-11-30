module Enemy;

bool Enemy::HasHitPlayer() const
{
    return hasHitPlayer;
}

void Enemy::MarkHitPlayer()
{
    hasHitPlayer = true;
}

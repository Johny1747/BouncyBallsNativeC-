#include "Physics.h"
#include "../Renderer/Draw.h"
#include <cmath>
#include <algorithm>
#include <unordered_map>

namespace Physics {

    static std::vector<Ball> balls;
    static PhysicsParams params;

    // Spatial grid for efficient collision detection
    // Instead of checking every ball against every other ball,
    // we divide space into cells and only check nearby balls
    struct GridCell {
        int x, y, z;

        bool operator==(const GridCell& other) const {
            return x == other.x && y == other.y && z == other.z;
        }
    };

    struct GridCellHash {
        size_t operator()(const GridCell& cell) const {
            // Mix coordinates to get a unique hash
            return (static_cast<size_t>(cell.x) * 73856093) ^
                   (static_cast<size_t>(cell.y) * 19349663) ^
                   (static_cast<size_t>(cell.z) * 83492791);
        }
    };

    static float spatialGridCellSize = 2.0f;
    static std::unordered_map<GridCell, std::vector<size_t>, GridCellHash> spatialGrid;

    // Helper math functions
    namespace {
        inline float Dot(const Math::Vector3& a, const Math::Vector3& b) {
            return a.x * b.x + a.y * b.y + a.z * b.z;
        }

        // Squared length avoids expensive sqrt when we just need to compare distances
        inline float LengthSquared(const Math::Vector3& v) {
            return v.x * v.x + v.y * v.y + v.z * v.z;
        }

        inline float Length(const Math::Vector3& v) {
            return std::sqrt(LengthSquared(v));
        }

        // Fast approximate inverse square root
        inline float FastInvSqrt(float x) {
            float halfx = 0.5f * x;
            int i = *(int*)&x;
            i = 0x5f3759df - (i >> 1);
            x = *(float*)&i;
            x = x * (1.5f - halfx * x * x);
            return x;
        }

        inline Math::Vector3 FastNormalize(const Math::Vector3& v) {
            float lenSq = LengthSquared(v);
            if (lenSq > 0.0001f) {
                float invLen = FastInvSqrt(lenSq);
                return v * invLen;
            }
            return { 0.0f, 0.0f, 0.0f };
        }

        inline float DistanceSquared(const Math::Vector3& a, const Math::Vector3& b) {
            return LengthSquared(a - b);
        }

        inline GridCell WorldToGrid(const Math::Vector3& pos) {
            return {
                static_cast<int>(std::floor(pos.x / spatialGridCellSize)),
                static_cast<int>(std::floor(pos.y / spatialGridCellSize)),
                static_cast<int>(std::floor(pos.z / spatialGridCellSize))
            };
        }
    }

    void InitPhysics() {
        balls.clear();
        balls.reserve(1000);  // Pre-allocate to avoid growing the vector multiple times
        params = PhysicsParams();
        spatialGrid.clear();
    }

    void UpdatePhysics(float deltaTime) {
        // Cap deltaTime to prevent physics explosions on lag spikes
        deltaTime = std::min(deltaTime, 0.016f);

        const float sleepVelocityThreshold = 0.05f;
        const float sleepVelocityThresholdSq = sleepVelocityThreshold * sleepVelocityThreshold;

        // Update each ball's physics
        for (auto& ball : balls) {
            // Skip sleeping balls - they're at rest and don't need updates
            if (ball.isSleeping) continue;

            // Apply gravity
            ball.velocity = ball.velocity + params.gravity * deltaTime;

            // Air resistance
            ball.velocity = ball.velocity * params.friction;

            // Update position
            ball.position = ball.position + ball.velocity * deltaTime;

            // Handle ground collision
            if (ball.position.y - ball.radius <= params.groundY) {
                ball.position.y = params.groundY + ball.radius;

                // Bounce with energy loss
                ball.velocity.y = -ball.velocity.y * params.bounceDamping;

                // Ground friction slows horizontal movement
                ball.velocity.x *= 0.95f;
                ball.velocity.z *= 0.95f;

                // Stop very small bounces
                if (std::abs(ball.velocity.y) < 0.1f) {
                    ball.velocity.y = 0.0f;
                }
            }

            // Put ball to sleep if it's barely moving on the ground
            if (ball.position.y - ball.radius <= params.groundY + 0.01f) {
                float velSq = LengthSquared(ball.velocity);
                if (velSq < sleepVelocityThresholdSq) {
                    ball.isSleeping = true;
                    ball.velocity = { 0.0f, 0.0f, 0.0f };
                }
            }
        }

        // Build spatial grid for collision detection
        // This makes collision detection much faster for lots of balls
        spatialGrid.clear();

        // Find the largest ball to determine grid cell size
        float maxRadius = 0.5f;
        for (const auto& ball : balls) {
            if (ball.radius > maxRadius) maxRadius = ball.radius;
        }
        spatialGridCellSize = maxRadius * 2.0f;

        // Place each ball into its grid cell
        for (size_t i = 0; i < balls.size(); ++i) {
            if (balls[i].isSleeping) continue;

            GridCell cell = WorldToGrid(balls[i].position);
            spatialGrid[cell].push_back(i);
        }

        // Find potential collision pairs
        // Only check balls in the same cell or adjacent cells
        std::vector<std::pair<size_t, size_t>> collisionPairs;
        collisionPairs.reserve(balls.size());

        for (auto it = spatialGrid.begin(); it != spatialGrid.end(); ++it) {
            const GridCell& cell = it->first;
            const std::vector<size_t>& ballIndices = it->second;

            // Check balls within the same cell
            for (size_t i = 0; i < ballIndices.size(); ++i) {
                for (size_t j = i + 1; j < ballIndices.size(); ++j) {
                    collisionPairs.push_back(std::make_pair(ballIndices[i], ballIndices[j]));
                }
            }

            // Check balls in adjacent cells
            for (int dx = -1; dx <= 1; ++dx) {
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dz = -1; dz <= 1; ++dz) {
                        if (dx == 0 && dy == 0 && dz == 0) continue;

                        GridCell adjacentCell = { cell.x + dx, cell.y + dy, cell.z + dz };
                        auto adjIt = spatialGrid.find(adjacentCell);
                        if (adjIt != spatialGrid.end()) {
                            for (size_t k = 0; k < ballIndices.size(); ++k) {
                                size_t idx1 = ballIndices[k];
                                for (size_t m = 0; m < adjIt->second.size(); ++m) {
                                    size_t idx2 = adjIt->second[m];
                                    if (idx1 < idx2) {
                                        collisionPairs.push_back(std::make_pair(idx1, idx2));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // Handle collisions between balls
        for (size_t pairIdx = 0; pairIdx < collisionPairs.size(); ++pairIdx) {
            size_t i = collisionPairs[pairIdx].first;
            size_t j = collisionPairs[pairIdx].second;
            Ball& ball1 = balls[i];
            Ball& ball2 = balls[j];

            Math::Vector3 delta = ball2.position - ball1.position;
            float distSq = LengthSquared(delta);
            float minDist = ball1.radius + ball2.radius;
            float minDistSq = minDist * minDist;

            // Check if balls are overlapping
            if (distSq < minDistSq && distSq > 0.0001f) {
                float dist = std::sqrt(distSq);
                Math::Vector3 normal = FastNormalize(delta);

                // Push balls apart based on their masses
                float overlap = minDist - dist;
                float totalMass = ball1.mass + ball2.mass;
                float ratio1 = ball2.mass / totalMass;
                float ratio2 = ball1.mass / totalMass;

                ball1.position = ball1.position - normal * (overlap * ratio1);
                ball2.position = ball2.position + normal * (overlap * ratio2);

                // Calculate collision response
                Math::Vector3 relVel = ball2.velocity - ball1.velocity;
                float velAlongNormal = Dot(relVel, normal);

                // Only respond if balls are moving towards each other
                if (velAlongNormal < 0) {
                    float invMass1 = 1.0f / ball1.mass;
                    float invMass2 = 1.0f / ball2.mass;

                    // Calculate impulse for elastic collision
                    float restitution = params.collisionDamping;
                    float impulseScalar = -(1.0f + restitution) * velAlongNormal;
                    impulseScalar /= (invMass1 + invMass2);

                    Math::Vector3 impulse = normal * impulseScalar;
                    ball1.velocity = ball1.velocity - impulse * invMass1;
                    ball2.velocity = ball2.velocity + impulse * invMass2;

                    // Wake up both balls
                    ball1.isSleeping = false;
                    ball2.isSleeping = false;
                }
            }
        }
    }

    void RenderBalls() {
        for (const auto& ball : balls) {
            Draw::DrawSphere(ball.position, ball.radius, ball.color);
        }
    }

    void SpawnBall(Math::Vector3 position, Math::Vector3 velocity, float radius, Color::MColor color, float mass) {
        balls.emplace_back(position, velocity, radius, color, mass);
    }

    void ClearBalls() {
        balls.clear();
    }

    PhysicsParams& GetPhysicsParams() {
        return params;
    }

    void SetPhysicsParams(const PhysicsParams& newParams) {
        params = newParams;
    }

    int GetBallCount() {
        return static_cast<int>(balls.size());
    }

}

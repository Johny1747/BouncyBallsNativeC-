#pragma once
#include "../Math/Math.h"
#include "../Renderer/Color.h"
#include <vector>

namespace Physics {

    struct Ball {
        Math::Vector3 position;
        Math::Vector3 velocity;
        float radius;
        Color::MColor color;
        float mass;
        bool isSleeping;  // Sleeping balls don't update until hit

        Ball(Math::Vector3 pos, Math::Vector3 vel, float r, Color::MColor col, float m = 1.0f)
            : position(pos), velocity(vel), radius(r), color(col), mass(m), isSleeping(false) {}
    };

    struct PhysicsParams {
        Math::Vector3 gravity;      // Gravity force applied each frame
        float groundY;              // Where the ground plane is
        float bounceDamping;        // How much energy is lost when bouncing
        float friction;             // Air resistance
        float collisionDamping;     // Energy loss when balls collide

        PhysicsParams()
            : gravity{0.0f, -9.8f, 0.0f}
            , groundY(0.0f)
            , bounceDamping(0.8f)
            , friction(0.99f)
            , collisionDamping(0.9f)
        {}
    };

    void InitPhysics();
    void UpdatePhysics(float deltaTime);
    void RenderBalls();
    void SpawnBall(Math::Vector3 position, Math::Vector3 velocity, float radius, Color::MColor color, float mass = 1.0f);
    void ClearBalls();

    PhysicsParams& GetPhysicsParams();
    void SetPhysicsParams(const PhysicsParams& params);

    int GetBallCount();

}

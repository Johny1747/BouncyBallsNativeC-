// Math.h
#pragma once
#include <cmath>

namespace Math {

        // I don't have a vector by default :(    Let's invent it :) 
        struct Vector3 {
        float x, y, z;

        Vector3 operator+(const Vector3& other) const {
            return { x + other.x, y + other.y, z + other.z };
        }
        Vector3 operator-(const Vector3& other) const {
            return { x - other.x, y - other.y, z - other.z };
        }
        Vector3 operator*(float scalar) const {
            return { x * scalar, y * scalar, z * scalar };
        }

        // Additional utility functions for physics
        float Dot(const Vector3& other) const {
            return x * other.x + y * other.y + z * other.z;
        }

        float Length() const {
            return std::sqrt(x * x + y * y + z * z);
        }

        Vector3 Normalized() const {
            float len = Length();
            if (len > 0.0001f) {
                return { x / len, y / len, z / len };
            }
            return { 0.0f, 0.0f, 0.0f };
        }
    };

    struct Vertex {
        float x, y, z;      // Position
        float nx, ny, nz;   // Normal
    };

}

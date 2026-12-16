#include "Vector3.hpp"

namespace th20 {

float& FVector::operator[](int index) {
    return *reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(this) + index * sizeof(float));
}

FVector::FVector() noexcept : x(0.0f), y(0.0f), z(0.0f) {}

FVector::FVector(float x, float y, float z) : x(x), y(y), z(z) {}

FVector::FVector(float x, float y) : FVector(x, y, 0.0f) {}

FVector FVector::operator+(const FVector& other) const {
    return FVector(x + other.x, y + other.y, z + other.z);
}

FVector& FVector::operator-=(const FVector& other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
}

FVector FVector::operator-(const FVector& other) const {
    return FVector(x - other.x, y - other.y, z - other.z);
}

FVector FVector::operator*(float factor) const {
    return FVector(x * factor, y * factor, z * factor);
}

FVector FVector::operator/(float divisor) const {
    return FVector(x / divisor, y / divisor, z / divisor);
}

FVector& FVector::operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
    return *this;
}

FVector& FVector::operator+=(const FVector& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

} // namespace th20

namespace th20 {
FVector& FVector::operator/=(float divisor) {
    x /= divisor; y /= divisor; z /= divisor;
    return *this;
}
} // namespace th20

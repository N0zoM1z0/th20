#pragma once

struct D3DXMATRIX;

namespace th20 {

// Contiguous float matrix value. Construction clears all sixteen elements.
struct Matrix4 {
    float elements[4][4];
    Matrix4();
    // The same sixteen floats as the D3DX matrix type. A real call in the
    // original; the body folds with other functions that return this.
    D3DXMATRIX* as_d3dx();
    static constexpr Matrix4 identity_value() noexcept { return Matrix4(IdentityInit{}); }
private:
    struct IdentityInit {};
    constexpr explicit Matrix4(IdentityInit) noexcept
        : elements{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}} {}
};

static_assert(sizeof(Matrix4) == 64);

} // namespace th20

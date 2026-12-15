#include "Matrix4.hpp"
#include <cstring>

namespace th20 {

Matrix4::Matrix4() { std::memset(this, 0, sizeof(*this)); }
D3DXMATRIX* Matrix4::as_d3dx() { return reinterpret_cast<D3DXMATRIX*>(this); }

} // namespace th20

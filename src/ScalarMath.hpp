#pragma once

namespace th20::scalar_math {

// cdecl wrappers that widen arguments to double for the CRT and narrow the
// result.
float sine(float value);
float cosine(float value);
float absolute(float value);
float arccosine(float value);
float arctangent_single(float value);
float square_root(float value);
float arctangent(float y, float x);
// Float remainder computed through the double CRT.
float floating_remainder(float value, float divisor);

} // namespace th20::scalar_math

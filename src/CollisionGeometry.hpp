#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"

namespace th20::geometry {

// Comparison-based absolute value; keeps the sign of -0.0 and NaN.
float absolute(float value);
bool circle_point(float x, float y, float center_x, float center_y, float radius);
// Axis-aligned rectangle uses full dimensions and excludes its boundary.
bool rectangle_point(float x, float y, float center_x, float center_y,
                     float width, float height);

// Collinear segments are ordered by x, then compared by y. This decides
// the result for descending and vertical segments.
bool segment_intersection(float ax, float ay, float bx, float by,
                          float cx, float cy, float dx, float dy);
bool ellipse_point(float x, float y, float center_x, float center_y,
                   float axis_x, float axis_y, float direction);
// Polygon tests exclude points whose radial segment touches an edge.
// A nonpositive side count returns true.
bool regular_polygon_point(float x, float y, float center_x, float center_y,
                           float radius, float direction, int sides);
bool star_point(float x, float y, float center_x, float center_y,
                float radius_a, float radius_b, float direction, int sides);
bool circle_regular_polygon(float x, float y, float radius, float center_x, float center_y,
                            float shape_radius, float direction, int sides);
bool circle_star(float x, float y, float radius, float center_x, float center_y,
                 float radius_a, float radius_b, float direction, int sides);
// Containment shortcuts first, then at least eight perimeter samples.
bool circle_ellipse(float x, float y, float radius, float center_x, float center_y,
                    float axis_x, float axis_y, float direction);

// Four cyclic rectangle edges, shared by intersection routines.
extern const int rectangle_edges[4][2];
// These distances use XY even when the input has a z lane. Scalar endpoint
// arguments are interleaved: x1, x2, y1, y2.
float direction_xy(const FVector&,const FVector&);
float squared_norm_xy(float, float);
float norm_xy(float, float);
float squared_distance_xy(float, float, float, float);
float distance_xy(float, float, float, float);
float squared_distance_xy(const FVector&, const FVector&);
float distance_xy(const FVector&, const FVector&);
// A vertical line returns 1, slope 0 and its x as the intercept.
int line_parameters(float&, float&, float, float, float, float);
// Failure leaves outputs unchanged; vertical tolerances are 0.01 and 0.001.
int segment_intersection_point(float&, float&, float,float,float,float,float,float,float,float);
// Uses a finite +/-1000 line. The corner rotation is gated on the line
// direction, not the rectangle direction. Output z is unchanged.
int line_rectangle_intersections(FVector&,FVector&,const FVector&,float,float,float,float,float,float);
// Planar nearest point; the output takes center.z.
float nearest_width_segment(const FVector&,float,float,const FVector&,FVector&);
// Boundary-only segment tests return false for nonpositive side counts.
bool segment_regular_polygon(float,float,float,float,float,float,float,float,int);
bool segment_star(float,float,float,float,float,float,float,float,float,int);
bool rectangle_circle(float,float,float,float,float,float,float,float);
// Sampled test using rotated signed dimensions.
bool rectangle_ellipse(float,float,float,float,float,float,float,float,float,float);
// Polygon/star center shortcuts use the unrotated rectangle.
bool rectangle_regular_polygon(float,float,float,float,float,float,float,float,float,int);
bool rectangle_rectangle(float,float,float,float,float,float,float,float,float,float);
bool rectangle_star(float,float,float,float,float,float,float,float,float,float,int);
bool rectangle_contains_any_four(float,float,float,float,float,const Vector2*);
// Inclusive rotated point test, unlike strict axis-aligned rectangle_point.
bool rotated_rectangle_point(float,float,float,float,float,float,float);

} // namespace th20::geometry

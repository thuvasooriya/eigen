#ifndef EIGEN_C_H
#define EIGEN_C_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { float data[4]; } EigenMatrix2f;
typedef struct { float data[9]; } EigenMatrix3f;
typedef struct { float data[16]; } EigenMatrix4f;

typedef struct { double data[4]; } EigenMatrix2d;
typedef struct { double data[9]; } EigenMatrix3d;
typedef struct { double data[16]; } EigenMatrix4d;

typedef struct { float data[2]; } EigenVector2f;
typedef struct { float data[3]; } EigenVector3f;
typedef struct { float data[4]; } EigenVector4f;

typedef struct { double data[2]; } EigenVector2d;
typedef struct { double data[3]; } EigenVector3d;
typedef struct { double data[4]; } EigenVector4d;

typedef struct { float data[4]; } EigenQuaternionf;
typedef struct { double data[4]; } EigenQuaterniond;

// matrix2f operations
void eigen_matrix2f_set_zero(EigenMatrix2f* m);
void eigen_matrix2f_set_identity(EigenMatrix2f* m);
void eigen_matrix2f_add(const EigenMatrix2f* a, const EigenMatrix2f* b, EigenMatrix2f* result);
void eigen_matrix2f_sub(const EigenMatrix2f* a, const EigenMatrix2f* b, EigenMatrix2f* result);
void eigen_matrix2f_mul(const EigenMatrix2f* a, const EigenMatrix2f* b, EigenMatrix2f* result);
void eigen_matrix2f_scale(const EigenMatrix2f* m, float s, EigenMatrix2f* result);
void eigen_matrix2f_transpose(const EigenMatrix2f* m, EigenMatrix2f* result);
bool eigen_matrix2f_inverse(const EigenMatrix2f* m, EigenMatrix2f* result);
float eigen_matrix2f_determinant(const EigenMatrix2f* m);
float eigen_matrix2f_norm(const EigenMatrix2f* m);
void eigen_matrix2f_mul_vector(const EigenMatrix2f* m, const EigenVector2f* v, EigenVector2f* result);

// matrix3f operations
void eigen_matrix3f_set_zero(EigenMatrix3f* m);
void eigen_matrix3f_set_identity(EigenMatrix3f* m);
void eigen_matrix3f_add(const EigenMatrix3f* a, const EigenMatrix3f* b, EigenMatrix3f* result);
void eigen_matrix3f_sub(const EigenMatrix3f* a, const EigenMatrix3f* b, EigenMatrix3f* result);
void eigen_matrix3f_mul(const EigenMatrix3f* a, const EigenMatrix3f* b, EigenMatrix3f* result);
void eigen_matrix3f_scale(const EigenMatrix3f* m, float s, EigenMatrix3f* result);
void eigen_matrix3f_transpose(const EigenMatrix3f* m, EigenMatrix3f* result);
bool eigen_matrix3f_inverse(const EigenMatrix3f* m, EigenMatrix3f* result);
float eigen_matrix3f_determinant(const EigenMatrix3f* m);
float eigen_matrix3f_norm(const EigenMatrix3f* m);
void eigen_matrix3f_mul_vector(const EigenMatrix3f* m, const EigenVector3f* v, EigenVector3f* result);

// matrix4f operations
void eigen_matrix4f_set_zero(EigenMatrix4f* m);
void eigen_matrix4f_set_identity(EigenMatrix4f* m);
void eigen_matrix4f_add(const EigenMatrix4f* a, const EigenMatrix4f* b, EigenMatrix4f* result);
void eigen_matrix4f_sub(const EigenMatrix4f* a, const EigenMatrix4f* b, EigenMatrix4f* result);
void eigen_matrix4f_mul(const EigenMatrix4f* a, const EigenMatrix4f* b, EigenMatrix4f* result);
void eigen_matrix4f_scale(const EigenMatrix4f* m, float s, EigenMatrix4f* result);
void eigen_matrix4f_transpose(const EigenMatrix4f* m, EigenMatrix4f* result);
bool eigen_matrix4f_inverse(const EigenMatrix4f* m, EigenMatrix4f* result);
float eigen_matrix4f_determinant(const EigenMatrix4f* m);
float eigen_matrix4f_norm(const EigenMatrix4f* m);
void eigen_matrix4f_mul_vector(const EigenMatrix4f* m, const EigenVector4f* v, EigenVector4f* result);

// matrix2d operations
void eigen_matrix2d_set_zero(EigenMatrix2d* m);
void eigen_matrix2d_set_identity(EigenMatrix2d* m);
void eigen_matrix2d_add(const EigenMatrix2d* a, const EigenMatrix2d* b, EigenMatrix2d* result);
void eigen_matrix2d_sub(const EigenMatrix2d* a, const EigenMatrix2d* b, EigenMatrix2d* result);
void eigen_matrix2d_mul(const EigenMatrix2d* a, const EigenMatrix2d* b, EigenMatrix2d* result);
void eigen_matrix2d_scale(const EigenMatrix2d* m, double s, EigenMatrix2d* result);
void eigen_matrix2d_transpose(const EigenMatrix2d* m, EigenMatrix2d* result);
bool eigen_matrix2d_inverse(const EigenMatrix2d* m, EigenMatrix2d* result);
double eigen_matrix2d_determinant(const EigenMatrix2d* m);
double eigen_matrix2d_norm(const EigenMatrix2d* m);
void eigen_matrix2d_mul_vector(const EigenMatrix2d* m, const EigenVector2d* v, EigenVector2d* result);

// matrix3d operations
void eigen_matrix3d_set_zero(EigenMatrix3d* m);
void eigen_matrix3d_set_identity(EigenMatrix3d* m);
void eigen_matrix3d_add(const EigenMatrix3d* a, const EigenMatrix3d* b, EigenMatrix3d* result);
void eigen_matrix3d_sub(const EigenMatrix3d* a, const EigenMatrix3d* b, EigenMatrix3d* result);
void eigen_matrix3d_mul(const EigenMatrix3d* a, const EigenMatrix3d* b, EigenMatrix3d* result);
void eigen_matrix3d_scale(const EigenMatrix3d* m, double s, EigenMatrix3d* result);
void eigen_matrix3d_transpose(const EigenMatrix3d* m, EigenMatrix3d* result);
bool eigen_matrix3d_inverse(const EigenMatrix3d* m, EigenMatrix3d* result);
double eigen_matrix3d_determinant(const EigenMatrix3d* m);
double eigen_matrix3d_norm(const EigenMatrix3d* m);
void eigen_matrix3d_mul_vector(const EigenMatrix3d* m, const EigenVector3d* v, EigenVector3d* result);

// matrix4d operations
void eigen_matrix4d_set_zero(EigenMatrix4d* m);
void eigen_matrix4d_set_identity(EigenMatrix4d* m);
void eigen_matrix4d_add(const EigenMatrix4d* a, const EigenMatrix4d* b, EigenMatrix4d* result);
void eigen_matrix4d_sub(const EigenMatrix4d* a, const EigenMatrix4d* b, EigenMatrix4d* result);
void eigen_matrix4d_mul(const EigenMatrix4d* a, const EigenMatrix4d* b, EigenMatrix4d* result);
void eigen_matrix4d_scale(const EigenMatrix4d* m, double s, EigenMatrix4d* result);
void eigen_matrix4d_transpose(const EigenMatrix4d* m, EigenMatrix4d* result);
bool eigen_matrix4d_inverse(const EigenMatrix4d* m, EigenMatrix4d* result);
double eigen_matrix4d_determinant(const EigenMatrix4d* m);
double eigen_matrix4d_norm(const EigenMatrix4d* m);
void eigen_matrix4d_mul_vector(const EigenMatrix4d* m, const EigenVector4d* v, EigenVector4d* result);

// vector2f operations
void eigen_vector2f_set_zero(EigenVector2f* v);
float eigen_vector2f_dot(const EigenVector2f* a, const EigenVector2f* b);
float eigen_vector2f_norm(const EigenVector2f* v);
float eigen_vector2f_squared_norm(const EigenVector2f* v);
void eigen_vector2f_normalize(const EigenVector2f* v, EigenVector2f* result);
void eigen_vector2f_add(const EigenVector2f* a, const EigenVector2f* b, EigenVector2f* result);
void eigen_vector2f_sub(const EigenVector2f* a, const EigenVector2f* b, EigenVector2f* result);
void eigen_vector2f_scale(const EigenVector2f* v, float s, EigenVector2f* result);

// vector3f operations
void eigen_vector3f_set_zero(EigenVector3f* v);
float eigen_vector3f_dot(const EigenVector3f* a, const EigenVector3f* b);
void eigen_vector3f_cross(const EigenVector3f* a, const EigenVector3f* b, EigenVector3f* result);
float eigen_vector3f_norm(const EigenVector3f* v);
float eigen_vector3f_squared_norm(const EigenVector3f* v);
void eigen_vector3f_normalize(const EigenVector3f* v, EigenVector3f* result);
void eigen_vector3f_add(const EigenVector3f* a, const EigenVector3f* b, EigenVector3f* result);
void eigen_vector3f_sub(const EigenVector3f* a, const EigenVector3f* b, EigenVector3f* result);
void eigen_vector3f_scale(const EigenVector3f* v, float s, EigenVector3f* result);

// vector4f operations
void eigen_vector4f_set_zero(EigenVector4f* v);
float eigen_vector4f_dot(const EigenVector4f* a, const EigenVector4f* b);
float eigen_vector4f_norm(const EigenVector4f* v);
float eigen_vector4f_squared_norm(const EigenVector4f* v);
void eigen_vector4f_normalize(const EigenVector4f* v, EigenVector4f* result);
void eigen_vector4f_add(const EigenVector4f* a, const EigenVector4f* b, EigenVector4f* result);
void eigen_vector4f_sub(const EigenVector4f* a, const EigenVector4f* b, EigenVector4f* result);
void eigen_vector4f_scale(const EigenVector4f* v, float s, EigenVector4f* result);

// vector2d operations
void eigen_vector2d_set_zero(EigenVector2d* v);
double eigen_vector2d_dot(const EigenVector2d* a, const EigenVector2d* b);
double eigen_vector2d_norm(const EigenVector2d* v);
double eigen_vector2d_squared_norm(const EigenVector2d* v);
void eigen_vector2d_normalize(const EigenVector2d* v, EigenVector2d* result);
void eigen_vector2d_add(const EigenVector2d* a, const EigenVector2d* b, EigenVector2d* result);
void eigen_vector2d_sub(const EigenVector2d* a, const EigenVector2d* b, EigenVector2d* result);
void eigen_vector2d_scale(const EigenVector2d* v, double s, EigenVector2d* result);

// vector3d operations
void eigen_vector3d_set_zero(EigenVector3d* v);
double eigen_vector3d_dot(const EigenVector3d* a, const EigenVector3d* b);
void eigen_vector3d_cross(const EigenVector3d* a, const EigenVector3d* b, EigenVector3d* result);
double eigen_vector3d_norm(const EigenVector3d* v);
double eigen_vector3d_squared_norm(const EigenVector3d* v);
void eigen_vector3d_normalize(const EigenVector3d* v, EigenVector3d* result);
void eigen_vector3d_add(const EigenVector3d* a, const EigenVector3d* b, EigenVector3d* result);
void eigen_vector3d_sub(const EigenVector3d* a, const EigenVector3d* b, EigenVector3d* result);
void eigen_vector3d_scale(const EigenVector3d* v, double s, EigenVector3d* result);

// vector4d operations
void eigen_vector4d_set_zero(EigenVector4d* v);
double eigen_vector4d_dot(const EigenVector4d* a, const EigenVector4d* b);
double eigen_vector4d_norm(const EigenVector4d* v);
double eigen_vector4d_squared_norm(const EigenVector4d* v);
void eigen_vector4d_normalize(const EigenVector4d* v, EigenVector4d* result);
void eigen_vector4d_add(const EigenVector4d* a, const EigenVector4d* b, EigenVector4d* result);
void eigen_vector4d_sub(const EigenVector4d* a, const EigenVector4d* b, EigenVector4d* result);
void eigen_vector4d_scale(const EigenVector4d* v, double s, EigenVector4d* result);

// quaternion operations
void eigen_quaternionf_set_identity(EigenQuaternionf* q);
void eigen_quaternionf_from_axis_angle(const EigenVector3f* axis, float angle, EigenQuaternionf* result);
void eigen_quaternionf_from_rotation_matrix(const EigenMatrix3f* m, EigenQuaternionf* result);
void eigen_quaternionf_to_rotation_matrix(const EigenQuaternionf* q, EigenMatrix3f* result);
void eigen_quaternionf_mul(const EigenQuaternionf* a, const EigenQuaternionf* b, EigenQuaternionf* result);
void eigen_quaternionf_conjugate(const EigenQuaternionf* q, EigenQuaternionf* result);
void eigen_quaternionf_inverse(const EigenQuaternionf* q, EigenQuaternionf* result);
void eigen_quaternionf_normalize(const EigenQuaternionf* q, EigenQuaternionf* result);
void eigen_quaternionf_rotate_vector(const EigenQuaternionf* q, const EigenVector3f* v, EigenVector3f* result);
void eigen_quaternionf_slerp(const EigenQuaternionf* a, const EigenQuaternionf* b, float t, EigenQuaternionf* result);

void eigen_quaterniond_set_identity(EigenQuaterniond* q);
void eigen_quaterniond_from_axis_angle(const EigenVector3d* axis, double angle, EigenQuaterniond* result);
void eigen_quaterniond_from_rotation_matrix(const EigenMatrix3d* m, EigenQuaterniond* result);
void eigen_quaterniond_to_rotation_matrix(const EigenQuaterniond* q, EigenMatrix3d* result);
void eigen_quaterniond_mul(const EigenQuaterniond* a, const EigenQuaterniond* b, EigenQuaterniond* result);
void eigen_quaterniond_conjugate(const EigenQuaterniond* q, EigenQuaterniond* result);
void eigen_quaterniond_inverse(const EigenQuaterniond* q, EigenQuaterniond* result);
void eigen_quaterniond_normalize(const EigenQuaterniond* q, EigenQuaterniond* result);
void eigen_quaterniond_rotate_vector(const EigenQuaterniond* q, const EigenVector3d* v, EigenVector3d* result);
void eigen_quaterniond_slerp(const EigenQuaterniond* a, const EigenQuaterniond* b, double t, EigenQuaterniond* result);

#ifdef __cplusplus
}
#endif

#endif
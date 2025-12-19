#include "eigen_c.h"
#include <Eigen/Core>
#include <Eigen/Dense>
#include <Eigen/Geometry>

using namespace Eigen;

// matrix2f operations
void eigen_matrix2f_set_zero(EigenMatrix2f* m) {
    Map<Matrix2f>(m->data).setZero();
}

void eigen_matrix2f_set_identity(EigenMatrix2f* m) {
    Map<Matrix2f>(m->data).setIdentity();
}

void eigen_matrix2f_add(const EigenMatrix2f* a, const EigenMatrix2f* b, EigenMatrix2f* result) {
    Map<Matrix2f>(result->data) = Map<const Matrix2f>(a->data) + Map<const Matrix2f>(b->data);
}

void eigen_matrix2f_sub(const EigenMatrix2f* a, const EigenMatrix2f* b, EigenMatrix2f* result) {
    Map<Matrix2f>(result->data) = Map<const Matrix2f>(a->data) - Map<const Matrix2f>(b->data);
}

void eigen_matrix2f_mul(const EigenMatrix2f* a, const EigenMatrix2f* b, EigenMatrix2f* result) {
    Map<Matrix2f>(result->data) = Map<const Matrix2f>(a->data) * Map<const Matrix2f>(b->data);
}

void eigen_matrix2f_scale(const EigenMatrix2f* m, float s, EigenMatrix2f* result) {
    Map<Matrix2f>(result->data) = Map<const Matrix2f>(m->data) * s;
}

void eigen_matrix2f_transpose(const EigenMatrix2f* m, EigenMatrix2f* result) {
    Map<Matrix2f>(result->data) = Map<const Matrix2f>(m->data).transpose();
}

bool eigen_matrix2f_inverse(const EigenMatrix2f* m, EigenMatrix2f* result) {
    Matrix2f mat = Map<const Matrix2f>(m->data);
    bool invertible;
    Matrix2f inv;
    mat.computeInverseWithCheck(inv, invertible);
    if (invertible) {
        Map<Matrix2f>(result->data) = inv;
    }
    return invertible;
}

float eigen_matrix2f_determinant(const EigenMatrix2f* m) {
    return Map<const Matrix2f>(m->data).determinant();
}

float eigen_matrix2f_norm(const EigenMatrix2f* m) {
    return Map<const Matrix2f>(m->data).norm();
}

void eigen_matrix2f_mul_vector(const EigenMatrix2f* m, const EigenVector2f* v, EigenVector2f* result) {
    Map<Vector2f>(result->data) = Map<const Matrix2f>(m->data) * Map<const Vector2f>(v->data);
}

// matrix3f operations
void eigen_matrix3f_set_zero(EigenMatrix3f* m) {
    Map<Matrix3f>(m->data).setZero();
}

void eigen_matrix3f_set_identity(EigenMatrix3f* m) {
    Map<Matrix3f>(m->data).setIdentity();
}

void eigen_matrix3f_add(const EigenMatrix3f* a, const EigenMatrix3f* b, EigenMatrix3f* result) {
    Map<Matrix3f>(result->data) = Map<const Matrix3f>(a->data) + Map<const Matrix3f>(b->data);
}

void eigen_matrix3f_sub(const EigenMatrix3f* a, const EigenMatrix3f* b, EigenMatrix3f* result) {
    Map<Matrix3f>(result->data) = Map<const Matrix3f>(a->data) - Map<const Matrix3f>(b->data);
}

void eigen_matrix3f_mul(const EigenMatrix3f* a, const EigenMatrix3f* b, EigenMatrix3f* result) {
    Map<Matrix3f>(result->data) = Map<const Matrix3f>(a->data) * Map<const Matrix3f>(b->data);
}

void eigen_matrix3f_scale(const EigenMatrix3f* m, float s, EigenMatrix3f* result) {
    Map<Matrix3f>(result->data) = Map<const Matrix3f>(m->data) * s;
}

void eigen_matrix3f_transpose(const EigenMatrix3f* m, EigenMatrix3f* result) {
    Map<Matrix3f>(result->data) = Map<const Matrix3f>(m->data).transpose();
}

bool eigen_matrix3f_inverse(const EigenMatrix3f* m, EigenMatrix3f* result) {
    Matrix3f mat = Map<const Matrix3f>(m->data);
    bool invertible;
    Matrix3f inv;
    mat.computeInverseWithCheck(inv, invertible);
    if (invertible) {
        Map<Matrix3f>(result->data) = inv;
    }
    return invertible;
}

float eigen_matrix3f_determinant(const EigenMatrix3f* m) {
    return Map<const Matrix3f>(m->data).determinant();
}

float eigen_matrix3f_norm(const EigenMatrix3f* m) {
    return Map<const Matrix3f>(m->data).norm();
}

void eigen_matrix3f_mul_vector(const EigenMatrix3f* m, const EigenVector3f* v, EigenVector3f* result) {
    Map<Vector3f>(result->data) = Map<const Matrix3f>(m->data) * Map<const Vector3f>(v->data);
}

// matrix4f operations
void eigen_matrix4f_set_zero(EigenMatrix4f* m) {
    Map<Matrix4f>(m->data).setZero();
}

void eigen_matrix4f_set_identity(EigenMatrix4f* m) {
    Map<Matrix4f>(m->data).setIdentity();
}

void eigen_matrix4f_add(const EigenMatrix4f* a, const EigenMatrix4f* b, EigenMatrix4f* result) {
    Map<Matrix4f>(result->data) = Map<const Matrix4f>(a->data) + Map<const Matrix4f>(b->data);
}

void eigen_matrix4f_sub(const EigenMatrix4f* a, const EigenMatrix4f* b, EigenMatrix4f* result) {
    Map<Matrix4f>(result->data) = Map<const Matrix4f>(a->data) - Map<const Matrix4f>(b->data);
}

void eigen_matrix4f_mul(const EigenMatrix4f* a, const EigenMatrix4f* b, EigenMatrix4f* result) {
    Map<Matrix4f>(result->data) = Map<const Matrix4f>(a->data) * Map<const Matrix4f>(b->data);
}

void eigen_matrix4f_scale(const EigenMatrix4f* m, float s, EigenMatrix4f* result) {
    Map<Matrix4f>(result->data) = Map<const Matrix4f>(m->data) * s;
}

void eigen_matrix4f_transpose(const EigenMatrix4f* m, EigenMatrix4f* result) {
    Map<Matrix4f>(result->data) = Map<const Matrix4f>(m->data).transpose();
}

bool eigen_matrix4f_inverse(const EigenMatrix4f* m, EigenMatrix4f* result) {
    Matrix4f mat = Map<const Matrix4f>(m->data);
    bool invertible;
    Matrix4f inv;
    mat.computeInverseWithCheck(inv, invertible);
    if (invertible) {
        Map<Matrix4f>(result->data) = inv;
    }
    return invertible;
}

float eigen_matrix4f_determinant(const EigenMatrix4f* m) {
    return Map<const Matrix4f>(m->data).determinant();
}

float eigen_matrix4f_norm(const EigenMatrix4f* m) {
    return Map<const Matrix4f>(m->data).norm();
}

void eigen_matrix4f_mul_vector(const EigenMatrix4f* m, const EigenVector4f* v, EigenVector4f* result) {
    Map<Vector4f>(result->data) = Map<const Matrix4f>(m->data) * Map<const Vector4f>(v->data);
}

// matrix2d operations
void eigen_matrix2d_set_zero(EigenMatrix2d* m) {
    Map<Matrix2d>(m->data).setZero();
}

void eigen_matrix2d_set_identity(EigenMatrix2d* m) {
    Map<Matrix2d>(m->data).setIdentity();
}

void eigen_matrix2d_add(const EigenMatrix2d* a, const EigenMatrix2d* b, EigenMatrix2d* result) {
    Map<Matrix2d>(result->data) = Map<const Matrix2d>(a->data) + Map<const Matrix2d>(b->data);
}

void eigen_matrix2d_sub(const EigenMatrix2d* a, const EigenMatrix2d* b, EigenMatrix2d* result) {
    Map<Matrix2d>(result->data) = Map<const Matrix2d>(a->data) - Map<const Matrix2d>(b->data);
}

void eigen_matrix2d_mul(const EigenMatrix2d* a, const EigenMatrix2d* b, EigenMatrix2d* result) {
    Map<Matrix2d>(result->data) = Map<const Matrix2d>(a->data) * Map<const Matrix2d>(b->data);
}

void eigen_matrix2d_scale(const EigenMatrix2d* m, double s, EigenMatrix2d* result) {
    Map<Matrix2d>(result->data) = Map<const Matrix2d>(m->data) * s;
}

void eigen_matrix2d_transpose(const EigenMatrix2d* m, EigenMatrix2d* result) {
    Map<Matrix2d>(result->data) = Map<const Matrix2d>(m->data).transpose();
}

bool eigen_matrix2d_inverse(const EigenMatrix2d* m, EigenMatrix2d* result) {
    Matrix2d mat = Map<const Matrix2d>(m->data);
    bool invertible;
    Matrix2d inv;
    mat.computeInverseWithCheck(inv, invertible);
    if (invertible) {
        Map<Matrix2d>(result->data) = inv;
    }
    return invertible;
}

double eigen_matrix2d_determinant(const EigenMatrix2d* m) {
    return Map<const Matrix2d>(m->data).determinant();
}

double eigen_matrix2d_norm(const EigenMatrix2d* m) {
    return Map<const Matrix2d>(m->data).norm();
}

void eigen_matrix2d_mul_vector(const EigenMatrix2d* m, const EigenVector2d* v, EigenVector2d* result) {
    Map<Vector2d>(result->data) = Map<const Matrix2d>(m->data) * Map<const Vector2d>(v->data);
}

// matrix3d operations
void eigen_matrix3d_set_zero(EigenMatrix3d* m) {
    Map<Matrix3d>(m->data).setZero();
}

void eigen_matrix3d_set_identity(EigenMatrix3d* m) {
    Map<Matrix3d>(m->data).setIdentity();
}

void eigen_matrix3d_add(const EigenMatrix3d* a, const EigenMatrix3d* b, EigenMatrix3d* result) {
    Map<Matrix3d>(result->data) = Map<const Matrix3d>(a->data) + Map<const Matrix3d>(b->data);
}

void eigen_matrix3d_sub(const EigenMatrix3d* a, const EigenMatrix3d* b, EigenMatrix3d* result) {
    Map<Matrix3d>(result->data) = Map<const Matrix3d>(a->data) - Map<const Matrix3d>(b->data);
}

void eigen_matrix3d_mul(const EigenMatrix3d* a, const EigenMatrix3d* b, EigenMatrix3d* result) {
    Map<Matrix3d>(result->data) = Map<const Matrix3d>(a->data) * Map<const Matrix3d>(b->data);
}

void eigen_matrix3d_scale(const EigenMatrix3d* m, double s, EigenMatrix3d* result) {
    Map<Matrix3d>(result->data) = Map<const Matrix3d>(m->data) * s;
}

void eigen_matrix3d_transpose(const EigenMatrix3d* m, EigenMatrix3d* result) {
    Map<Matrix3d>(result->data) = Map<const Matrix3d>(m->data).transpose();
}

bool eigen_matrix3d_inverse(const EigenMatrix3d* m, EigenMatrix3d* result) {
    Matrix3d mat = Map<const Matrix3d>(m->data);
    bool invertible;
    Matrix3d inv;
    mat.computeInverseWithCheck(inv, invertible);
    if (invertible) {
        Map<Matrix3d>(result->data) = inv;
    }
    return invertible;
}

double eigen_matrix3d_determinant(const EigenMatrix3d* m) {
    return Map<const Matrix3d>(m->data).determinant();
}

double eigen_matrix3d_norm(const EigenMatrix3d* m) {
    return Map<const Matrix3d>(m->data).norm();
}

void eigen_matrix3d_mul_vector(const EigenMatrix3d* m, const EigenVector3d* v, EigenVector3d* result) {
    Map<Vector3d>(result->data) = Map<const Matrix3d>(m->data) * Map<const Vector3d>(v->data);
}

// matrix4d operations
void eigen_matrix4d_set_zero(EigenMatrix4d* m) {
    Map<Matrix4d>(m->data).setZero();
}

void eigen_matrix4d_set_identity(EigenMatrix4d* m) {
    Map<Matrix4d>(m->data).setIdentity();
}

void eigen_matrix4d_add(const EigenMatrix4d* a, const EigenMatrix4d* b, EigenMatrix4d* result) {
    Map<Matrix4d>(result->data) = Map<const Matrix4d>(a->data) + Map<const Matrix4d>(b->data);
}

void eigen_matrix4d_sub(const EigenMatrix4d* a, const EigenMatrix4d* b, EigenMatrix4d* result) {
    Map<Matrix4d>(result->data) = Map<const Matrix4d>(a->data) - Map<const Matrix4d>(b->data);
}

void eigen_matrix4d_mul(const EigenMatrix4d* a, const EigenMatrix4d* b, EigenMatrix4d* result) {
    Map<Matrix4d>(result->data) = Map<const Matrix4d>(a->data) * Map<const Matrix4d>(b->data);
}

void eigen_matrix4d_scale(const EigenMatrix4d* m, double s, EigenMatrix4d* result) {
    Map<Matrix4d>(result->data) = Map<const Matrix4d>(m->data) * s;
}

void eigen_matrix4d_transpose(const EigenMatrix4d* m, EigenMatrix4d* result) {
    Map<Matrix4d>(result->data) = Map<const Matrix4d>(m->data).transpose();
}

bool eigen_matrix4d_inverse(const EigenMatrix4d* m, EigenMatrix4d* result) {
    Matrix4d mat = Map<const Matrix4d>(m->data);
    bool invertible;
    Matrix4d inv;
    mat.computeInverseWithCheck(inv, invertible);
    if (invertible) {
        Map<Matrix4d>(result->data) = inv;
    }
    return invertible;
}

double eigen_matrix4d_determinant(const EigenMatrix4d* m) {
    return Map<const Matrix4d>(m->data).determinant();
}

double eigen_matrix4d_norm(const EigenMatrix4d* m) {
    return Map<const Matrix4d>(m->data).norm();
}

void eigen_matrix4d_mul_vector(const EigenMatrix4d* m, const EigenVector4d* v, EigenVector4d* result) {
    Map<Vector4d>(result->data) = Map<const Matrix4d>(m->data) * Map<const Vector4d>(v->data);
}

// vector2f operations
void eigen_vector2f_set_zero(EigenVector2f* v) {
    Map<Vector2f>(v->data).setZero();
}

float eigen_vector2f_dot(const EigenVector2f* a, const EigenVector2f* b) {
    return Map<const Vector2f>(a->data).dot(Map<const Vector2f>(b->data));
}

float eigen_vector2f_norm(const EigenVector2f* v) {
    return Map<const Vector2f>(v->data).norm();
}

float eigen_vector2f_squared_norm(const EigenVector2f* v) {
    return Map<const Vector2f>(v->data).squaredNorm();
}

void eigen_vector2f_normalize(const EigenVector2f* v, EigenVector2f* result) {
    Map<Vector2f>(result->data) = Map<const Vector2f>(v->data).normalized();
}

void eigen_vector2f_add(const EigenVector2f* a, const EigenVector2f* b, EigenVector2f* result) {
    Map<Vector2f>(result->data) = Map<const Vector2f>(a->data) + Map<const Vector2f>(b->data);
}

void eigen_vector2f_sub(const EigenVector2f* a, const EigenVector2f* b, EigenVector2f* result) {
    Map<Vector2f>(result->data) = Map<const Vector2f>(a->data) - Map<const Vector2f>(b->data);
}

void eigen_vector2f_scale(const EigenVector2f* v, float s, EigenVector2f* result) {
    Map<Vector2f>(result->data) = Map<const Vector2f>(v->data) * s;
}

// vector3f operations
void eigen_vector3f_set_zero(EigenVector3f* v) {
    Map<Vector3f>(v->data).setZero();
}

float eigen_vector3f_dot(const EigenVector3f* a, const EigenVector3f* b) {
    return Map<const Vector3f>(a->data).dot(Map<const Vector3f>(b->data));
}

void eigen_vector3f_cross(const EigenVector3f* a, const EigenVector3f* b, EigenVector3f* result) {
    Map<Vector3f>(result->data) = Map<const Vector3f>(a->data).cross(Map<const Vector3f>(b->data));
}

float eigen_vector3f_norm(const EigenVector3f* v) {
    return Map<const Vector3f>(v->data).norm();
}

float eigen_vector3f_squared_norm(const EigenVector3f* v) {
    return Map<const Vector3f>(v->data).squaredNorm();
}

void eigen_vector3f_normalize(const EigenVector3f* v, EigenVector3f* result) {
    Map<Vector3f>(result->data) = Map<const Vector3f>(v->data).normalized();
}

void eigen_vector3f_add(const EigenVector3f* a, const EigenVector3f* b, EigenVector3f* result) {
    Map<Vector3f>(result->data) = Map<const Vector3f>(a->data) + Map<const Vector3f>(b->data);
}

void eigen_vector3f_sub(const EigenVector3f* a, const EigenVector3f* b, EigenVector3f* result) {
    Map<Vector3f>(result->data) = Map<const Vector3f>(a->data) - Map<const Vector3f>(b->data);
}

void eigen_vector3f_scale(const EigenVector3f* v, float s, EigenVector3f* result) {
    Map<Vector3f>(result->data) = Map<const Vector3f>(v->data) * s;
}

// vector4f operations
void eigen_vector4f_set_zero(EigenVector4f* v) {
    Map<Vector4f>(v->data).setZero();
}

float eigen_vector4f_dot(const EigenVector4f* a, const EigenVector4f* b) {
    return Map<const Vector4f>(a->data).dot(Map<const Vector4f>(b->data));
}

float eigen_vector4f_norm(const EigenVector4f* v) {
    return Map<const Vector4f>(v->data).norm();
}

float eigen_vector4f_squared_norm(const EigenVector4f* v) {
    return Map<const Vector4f>(v->data).squaredNorm();
}

void eigen_vector4f_normalize(const EigenVector4f* v, EigenVector4f* result) {
    Map<Vector4f>(result->data) = Map<const Vector4f>(v->data).normalized();
}

void eigen_vector4f_add(const EigenVector4f* a, const EigenVector4f* b, EigenVector4f* result) {
    Map<Vector4f>(result->data) = Map<const Vector4f>(a->data) + Map<const Vector4f>(b->data);
}

void eigen_vector4f_sub(const EigenVector4f* a, const EigenVector4f* b, EigenVector4f* result) {
    Map<Vector4f>(result->data) = Map<const Vector4f>(a->data) - Map<const Vector4f>(b->data);
}

void eigen_vector4f_scale(const EigenVector4f* v, float s, EigenVector4f* result) {
    Map<Vector4f>(result->data) = Map<const Vector4f>(v->data) * s;
}

// vector2d operations
void eigen_vector2d_set_zero(EigenVector2d* v) {
    Map<Vector2d>(v->data).setZero();
}

double eigen_vector2d_dot(const EigenVector2d* a, const EigenVector2d* b) {
    return Map<const Vector2d>(a->data).dot(Map<const Vector2d>(b->data));
}

double eigen_vector2d_norm(const EigenVector2d* v) {
    return Map<const Vector2d>(v->data).norm();
}

double eigen_vector2d_squared_norm(const EigenVector2d* v) {
    return Map<const Vector2d>(v->data).squaredNorm();
}

void eigen_vector2d_normalize(const EigenVector2d* v, EigenVector2d* result) {
    Map<Vector2d>(result->data) = Map<const Vector2d>(v->data).normalized();
}

void eigen_vector2d_add(const EigenVector2d* a, const EigenVector2d* b, EigenVector2d* result) {
    Map<Vector2d>(result->data) = Map<const Vector2d>(a->data) + Map<const Vector2d>(b->data);
}

void eigen_vector2d_sub(const EigenVector2d* a, const EigenVector2d* b, EigenVector2d* result) {
    Map<Vector2d>(result->data) = Map<const Vector2d>(a->data) - Map<const Vector2d>(b->data);
}

void eigen_vector2d_scale(const EigenVector2d* v, double s, EigenVector2d* result) {
    Map<Vector2d>(result->data) = Map<const Vector2d>(v->data) * s;
}

// vector3d operations
void eigen_vector3d_set_zero(EigenVector3d* v) {
    Map<Vector3d>(v->data).setZero();
}

double eigen_vector3d_dot(const EigenVector3d* a, const EigenVector3d* b) {
    return Map<const Vector3d>(a->data).dot(Map<const Vector3d>(b->data));
}

void eigen_vector3d_cross(const EigenVector3d* a, const EigenVector3d* b, EigenVector3d* result) {
    Map<Vector3d>(result->data) = Map<const Vector3d>(a->data).cross(Map<const Vector3d>(b->data));
}

double eigen_vector3d_norm(const EigenVector3d* v) {
    return Map<const Vector3d>(v->data).norm();
}

double eigen_vector3d_squared_norm(const EigenVector3d* v) {
    return Map<const Vector3d>(v->data).squaredNorm();
}

void eigen_vector3d_normalize(const EigenVector3d* v, EigenVector3d* result) {
    Map<Vector3d>(result->data) = Map<const Vector3d>(v->data).normalized();
}

void eigen_vector3d_add(const EigenVector3d* a, const EigenVector3d* b, EigenVector3d* result) {
    Map<Vector3d>(result->data) = Map<const Vector3d>(a->data) + Map<const Vector3d>(b->data);
}

void eigen_vector3d_sub(const EigenVector3d* a, const EigenVector3d* b, EigenVector3d* result) {
    Map<Vector3d>(result->data) = Map<const Vector3d>(a->data) - Map<const Vector3d>(b->data);
}

void eigen_vector3d_scale(const EigenVector3d* v, double s, EigenVector3d* result) {
    Map<Vector3d>(result->data) = Map<const Vector3d>(v->data) * s;
}

// vector4d operations
void eigen_vector4d_set_zero(EigenVector4d* v) {
    Map<Vector4d>(v->data).setZero();
}

double eigen_vector4d_dot(const EigenVector4d* a, const EigenVector4d* b) {
    return Map<const Vector4d>(a->data).dot(Map<const Vector4d>(b->data));
}

double eigen_vector4d_norm(const EigenVector4d* v) {
    return Map<const Vector4d>(v->data).norm();
}

double eigen_vector4d_squared_norm(const EigenVector4d* v) {
    return Map<const Vector4d>(v->data).squaredNorm();
}

void eigen_vector4d_normalize(const EigenVector4d* v, EigenVector4d* result) {
    Map<Vector4d>(result->data) = Map<const Vector4d>(v->data).normalized();
}

void eigen_vector4d_add(const EigenVector4d* a, const EigenVector4d* b, EigenVector4d* result) {
    Map<Vector4d>(result->data) = Map<const Vector4d>(a->data) + Map<const Vector4d>(b->data);
}

void eigen_vector4d_sub(const EigenVector4d* a, const EigenVector4d* b, EigenVector4d* result) {
    Map<Vector4d>(result->data) = Map<const Vector4d>(a->data) - Map<const Vector4d>(b->data);
}

void eigen_vector4d_scale(const EigenVector4d* v, double s, EigenVector4d* result) {
    Map<Vector4d>(result->data) = Map<const Vector4d>(v->data) * s;
}

// quaternion float operations
void eigen_quaternionf_set_identity(EigenQuaternionf* q) {
    Map<Quaternionf>(q->data).setIdentity();
}

void eigen_quaternionf_from_axis_angle(const EigenVector3f* axis, float angle, EigenQuaternionf* result) {
    Map<Quaternionf>(result->data) = Quaternionf(AngleAxisf(angle, Map<const Vector3f>(axis->data)));
}

void eigen_quaternionf_from_rotation_matrix(const EigenMatrix3f* m, EigenQuaternionf* result) {
    Map<Quaternionf>(result->data) = Quaternionf(Map<const Matrix3f>(m->data));
}

void eigen_quaternionf_to_rotation_matrix(const EigenQuaternionf* q, EigenMatrix3f* result) {
    Map<Matrix3f>(result->data) = Map<const Quaternionf>(q->data).toRotationMatrix();
}

void eigen_quaternionf_mul(const EigenQuaternionf* a, const EigenQuaternionf* b, EigenQuaternionf* result) {
    Map<Quaternionf>(result->data) = Map<const Quaternionf>(a->data) * Map<const Quaternionf>(b->data);
}

void eigen_quaternionf_conjugate(const EigenQuaternionf* q, EigenQuaternionf* result) {
    Map<Quaternionf>(result->data) = Map<const Quaternionf>(q->data).conjugate();
}

void eigen_quaternionf_inverse(const EigenQuaternionf* q, EigenQuaternionf* result) {
    Map<Quaternionf>(result->data) = Map<const Quaternionf>(q->data).inverse();
}

void eigen_quaternionf_normalize(const EigenQuaternionf* q, EigenQuaternionf* result) {
    Map<Quaternionf>(result->data) = Map<const Quaternionf>(q->data).normalized();
}

void eigen_quaternionf_rotate_vector(const EigenQuaternionf* q, const EigenVector3f* v, EigenVector3f* result) {
    Map<Vector3f>(result->data) = Map<const Quaternionf>(q->data) * Map<const Vector3f>(v->data);
}

void eigen_quaternionf_slerp(const EigenQuaternionf* a, const EigenQuaternionf* b, float t, EigenQuaternionf* result) {
    Map<Quaternionf>(result->data) = Map<const Quaternionf>(a->data).slerp(t, Map<const Quaternionf>(b->data));
}

// quaternion double operations
void eigen_quaterniond_set_identity(EigenQuaterniond* q) {
    Map<Quaterniond>(q->data).setIdentity();
}

void eigen_quaterniond_from_axis_angle(const EigenVector3d* axis, double angle, EigenQuaterniond* result) {
    Map<Quaterniond>(result->data) = Quaterniond(AngleAxisd(angle, Map<const Vector3d>(axis->data)));
}

void eigen_quaterniond_from_rotation_matrix(const EigenMatrix3d* m, EigenQuaterniond* result) {
    Map<Quaterniond>(result->data) = Quaterniond(Map<const Matrix3d>(m->data));
}

void eigen_quaterniond_to_rotation_matrix(const EigenQuaterniond* q, EigenMatrix3d* result) {
    Map<Matrix3d>(result->data) = Map<const Quaterniond>(q->data).toRotationMatrix();
}

void eigen_quaterniond_mul(const EigenQuaterniond* a, const EigenQuaterniond* b, EigenQuaterniond* result) {
    Map<Quaterniond>(result->data) = Map<const Quaterniond>(a->data) * Map<const Quaterniond>(b->data);
}

void eigen_quaterniond_conjugate(const EigenQuaterniond* q, EigenQuaterniond* result) {
    Map<Quaterniond>(result->data) = Map<const Quaterniond>(q->data).conjugate();
}

void eigen_quaterniond_inverse(const EigenQuaterniond* q, EigenQuaterniond* result) {
    Map<Quaterniond>(result->data) = Map<const Quaterniond>(q->data).inverse();
}

void eigen_quaterniond_normalize(const EigenQuaterniond* q, EigenQuaterniond* result) {
    Map<Quaterniond>(result->data) = Map<const Quaterniond>(q->data).normalized();
}

void eigen_quaterniond_rotate_vector(const EigenQuaterniond* q, const EigenVector3d* v, EigenVector3d* result) {
    Map<Vector3d>(result->data) = Map<const Quaterniond>(q->data) * Map<const Vector3d>(v->data);
}

void eigen_quaterniond_slerp(const EigenQuaterniond* a, const EigenQuaterniond* b, double t, EigenQuaterniond* result) {
    Map<Quaterniond>(result->data) = Map<const Quaterniond>(a->data).slerp(t, Map<const Quaterniond>(b->data));
}
#include <Eigen/Core>
#include <Eigen/Dense>
#include <iostream>

int main() {
    Eigen::Matrix3f mat;
    mat << 1, 2, 3,
           4, 5, 6,
           7, 8, 9;

    Eigen::Vector3f vec(1, 0, 0);

    Eigen::Vector3f result = mat * vec;

    std::cout << "Matrix:\n" << mat << "\n\n";
    std::cout << "Vector: " << vec.transpose() << "\n\n";
    std::cout << "Result: " << result.transpose() << "\n\n";

    Eigen::Matrix3f identity = Eigen::Matrix3f::Identity();
    std::cout << "Identity:\n" << identity << "\n\n";

    Eigen::Matrix2f m2;
    m2 << 1, 2,
          3, 4;
    std::cout << "2x2 Matrix:\n" << m2 << "\n";
    std::cout << "Determinant: " << m2.determinant() << "\n";
    std::cout << "Inverse:\n" << m2.inverse() << "\n";

    return 0;
}
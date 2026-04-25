
#ifndef SJTU_COMPLEX_HPP
#define SJTU_COMPLEX_HPP

#include <cmath>     // 数学函数
#include <iomanip>   // 控制输出格式
#include <iostream>  // 输入输出
#include <stdexcept> // 异常处理
// 你不可以使用任何其他的头文件!

namespace sjtu {

class divided_by_zero final : public std::exception {
public:
  divided_by_zero() = default;
  ~divided_by_zero() = default;
  const char *what() const noexcept override {
    return "complex divided by zero!";
  }
};

// 用于判断浮点数的符号.
inline int sign(double x) {
  const double eps = 1e-6;
  return (x > eps) - (x < -eps);
}

// 请保留所有的接口声明，即使你没有实现它们。
// 否则可能出现编译错误，无法通过部分测试点.
// TODO 补全类的实现
class complex {
private:
  double a, b; // a + bi
public:
  // 默认构造函数 - 初始化为 0+0i
  complex() : a(0.0), b(0.0) {}
  
  // 构造函数 - 用一个数值构造，虚部为0
  complex(double a) : a(a), b(0.0) {}
  
  // 构造函数 - 用两个数值构造
  complex(double a, double b) : a(a), b(b) {}

  // 返回实部的引用
  double &real() { return a; }
  
  // 返回虚部的引用
  double &imag() { return b; }

  // 返回负数 (-a - bi)
  complex operator-() const { return complex(-a, -b); }
  
  // 返回共轭复数 (a - bi)
  complex operator~() const { return complex(a, -b); }

  // 加法 (a+c) + (b+d)i
  complex operator+(const complex &rhs) const { 
    return complex(a + rhs.a, b + rhs.b); 
  }
  
  // 减法 (a-c) + (b-d)i
  complex operator-(const complex &rhs) const { 
    return complex(a - rhs.a, b - rhs.b); 
  }
  
  // 乘法 (a*c - b*d) + (a*d + b*c)i
  complex operator*(const complex &rhs) const { 
    return complex(a * rhs.a - b * rhs.b, a * rhs.b + b * rhs.a); 
  }
  
  // 除法 (a*c + b*d)/(c^2 + d^2) + (b*c - a*d)/(c^2 + d^2)i
  complex operator/(const complex &rhs) const { 
    // Check for division by zero
    if (std::fabs(rhs.a) < 1e-6 && std::fabs(rhs.b) < 1e-6) {
      throw divided_by_zero();
    }
    double denominator = rhs.a * rhs.a + rhs.b * rhs.b;
    return complex((a * rhs.a + b * rhs.b) / denominator, 
                   (b * rhs.a - a * rhs.b) / denominator); 
  }

  // 加法赋值
  complex &operator+=(const complex &rhs) {
    a += rhs.a;
    b += rhs.b;
    return *this;
  }
  
  // 减法赋值
  complex &operator-=(const complex &rhs) {
    a -= rhs.a;
    b -= rhs.b;
    return *this;
  }
  
  // 乘法赋值
  complex &operator*=(const complex &rhs) {
    double new_a = a * rhs.a - b * rhs.b;
    double new_b = a * rhs.b + b * rhs.a;
    a = new_a;
    b = new_b;
    return *this;
  }
  
  // 除法赋值
  complex &operator/=(const complex &rhs) {
    // Check for division by zero
    if (std::fabs(rhs.a) < 1e-6 && std::fabs(rhs.b) < 1e-6) {
      throw divided_by_zero();
    }
    double denominator = rhs.a * rhs.a + rhs.b * rhs.b;
    double new_a = (a * rhs.a + b * rhs.b) / denominator;
    double new_b = (b * rhs.a - a * rhs.b) / denominator;
    a = new_a;
    b = new_b;
    return *this;
  }

  // 判断相等 - 实部和虚部的差的绝对值都小于 1e-6
  bool operator==(const complex &rhs) const { 
    return std::fabs(a - rhs.a) < 1e-6 && std::fabs(b - rhs.b) < 1e-6; 
  }

  // 转换为 bool - 当且仅当复数的值为 0 时返回 false
  explicit operator bool() const { 
    return !(std::fabs(a) < 1e-6 && std::fabs(b) < 1e-6); 
  }

  // 输出运算符
  friend std::ostream &operator<<(std::ostream &os, const complex &x) {
    // Set output format to fixed with 6 decimal places
    os << std::fixed << std::setprecision(6);
    
    // Output real part
    if (x.a < -1e-6) {
      os << x.a;
    } else if (x.a > 1e-6) {
      os << x.a;
    } else {
      os << "0.000000";
    }
    
    // Output imaginary part with appropriate sign
    if (x.b < -1e-6) {
      os << "-" << std::fabs(x.b) << "i";
    } else if (x.b > 1e-6) {
      os << "+" << x.b << "i";
    } else {
      os << "+0.000000i";
    }
    
    return os;
  }
};

} // namespace sjtu

#endif

#ifndef CARRAY_H
#define CARRAY_H
#include <vector>

class cArray
{
private:
    std::vector<int> arr;

public:
    // === THIẾT LẬP ============================================================

    cArray(); // Hàm tạo mặc định (mảng rỗng)

    // === NHẬP / XUẤT ==========================================================

    void random(); // Tạo mảng ngẫu nhiên n phần tử trong đoạn [m, M]
    void xuat() const;  // In các phần tử mảng ra màn hình

    // === TÌM KIẾM / KIỂM TRA ===================================================

    int  findFrequency() const; // Đếm số lần xuất hiện của x trong mảng
    bool check() const; // Kiểm tra mảng có tăng dần không
    bool findMinOdd(int& result) const; // Tìm số lẻ nhỏ nhất trong mảng
    bool findMaxPrime(int& result) const; // Tìm số nguyên tố lớn nhất trong mảng

    // === SẮP XẾP ===============================================================

    void sapXepTang(); // Sắp xếp mảng tăng dần (Selection Sort)
    void sapXepGiam(); // Sắp xếp mảng giảm dần (Selection Sort)
};

#endif // CARRAY_H

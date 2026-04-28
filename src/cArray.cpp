#include <iostream>
#include <random>
#include "cArray.h"

using namespace std;

// ===============================================================================
// HÀM HỖ TRỢ (chỉ dùng nội bộ file)
// ===============================================================================

/* Hàm đọc số nguyên từ bàn phím, lặp lại nếu người dùng nhập sai.
 * Input   : prompt (const char*) – chuỗi nhắc nhập
 * Output  : val (int) – số nguyên hợp lệ
 * Giải thuật:
 *   1. In chuỗi prompt ra màn hình.
 *   2. Đọc giá trị vào val bằng cin >>.
 *   3. Nếu cin.fail() (nhập ký tự không phải số):
 *      - Gọi cin.clear() để xóa cờ lỗi.
 *      - Gọi cin.ignore() để bỏ dữ liệu rác trong buffer.
 *      - In thông báo lỗi và quay lại bước 1.
 *   4. Nếu hợp lệ, trả về val.
 */
static int readInt(const char* prompt)
{
    int val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (!cin.fail()) return val;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vui long nhap so nguyen.\n";
    }
}

/* Hàm kiểm tra một số nguyên có phải số nguyên tố không.
 * Input   : n (int) – số cần kiểm tra
 * Output  : true nếu n là số nguyên tố, false nếu không
 * Giải thuật:
 *   - n < 2: không phải nguyên tố.
 *   - n < 4: là nguyên tố (2 và 3).
 *   - Chia hết cho 2 hoặc 3: không phải nguyên tố.
 *   - Kiểm tra các ước từ 5 đến sqrt(n), bước nhảy 6 (dạng 6k±1).
 */
static bool isPrime(int n)
{
    if (n < 2) return false;
    if (n < 4) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    return true;
}

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo mặc định: mảng rỗng.
 * Input  : Không có
 * Output : Đối tượng cArray với vector rỗng
 */
cArray::cArray() {}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Phương thức: Tạo mảng ngẫu nhiên gồm n phần tử trong đoạn [m, M].
 * Giải thuật : Nhập n (> 0), nhập m và M (m < M) → dùng mt19937 với
 *              uniform_int_distribution để sinh số ngẫu nhiên vào arr.
 * Input      : Người dùng nhập n, m, M từ bàn phím
 * Output     : arr được cập nhật với n phần tử ngẫu nhiên trong [m, M]
 */
void cArray::random()
{
    int n;
    while (true)
    {
        n = readInt("Nhap so phan tu cua mang: ");
        if (n > 0) break;
        cout << "So phan tu phai la so nguyen duong, vui long nhap lai.\n";
    }

    int m, M;
    do
    {
        m = readInt("Nhap can duoi: ");
        M = readInt("Nhap can tren: ");
        if (m < M) break;
        cout << "Can duoi phai nho hon can tren, vui long nhap lai.\n";
    } while (true);

    mt19937 gen(random_device{}());
    uniform_int_distribution<int> dist(m, M);

    arr.resize(n);
    for (int& x : arr)
        x = dist(gen);
}

/* Phương thức: In các phần tử mảng ra màn hình.
 * Giải thuật : In tiêu đề → duyệt arr, in từng phần tử cách nhau bởi dấu cách.
 * Input      : Không có
 * Output     : Nội dung mảng được in ra stdout
 */
void cArray::xuat() const
{
    cout << "Mang so nguyen co " << arr.size() << " phan tu:\n";
    for (const int& x : arr)
        cout << x << ' ';
    cout << '\n';
}

// ===============================================================================
// TÌM KIẾM / KIỂM TRA
// ===============================================================================

/* Phương thức: Đếm số lần xuất hiện của x trong mảng.
 * Giải thuật : Nhập x → duyệt arr, đếm số phần tử bằng x.
 * Input      : Người dùng nhập x từ bàn phím
 * Output     : Số lần xuất hiện (int, >= 0)
 */
int cArray::findFrequency() const
{
    int x = readInt("Nhap so ban muon dem tan so: ");
    int count = 0;
    for (const int& val : arr)
        if (val == x) ++count;
    return count;
}

/* Phương thức: Kiểm tra mảng có được sắp xếp tăng dần không.
 * Giải thuật : Duyệt từ phần tử thứ 2, nếu phần tử nào nhỏ hơn hoặc bằng
 *              phần tử trước thì mảng không tăng dần → trả về false.
 *              Nếu duyệt hết mà không vi phạm → trả về true.
 * Input      : Không có
 * Output     : true nếu tăng dần, false nếu không
 */
bool cArray::check() const
{
    for (size_t i = 1; i < arr.size(); ++i)
        if (arr[i] <= arr[i - 1])
            return false;
    return true;
}

/* Phương thức: Tìm số lẻ nhỏ nhất trong mảng.
 * Giải thuật : Duyệt arr, tìm phần tử đầu tiên là số lẻ để khởi tạo min,
 *              tiếp tục duyệt và cập nhật nếu gặp số lẻ nhỏ hơn.
 * Input      : result (int&) – tham chiếu nhận kết quả nếu tìm thấy
 * Output     : true nếu tìm thấy (result được gán), false nếu không có số lẻ
 */
bool cArray::findMinOdd(int& result) const
{
    bool found = false;
    for (const int& val : arr)
    {
        if (val % 2 != 0)
        {
            if (!found || val < result)
                result = val;
            found = true;
        }
    }
    return found;
}

/* Phương thức: Tìm số nguyên tố lớn nhất trong mảng.
 * Giải thuật : Duyệt arr, tìm phần tử đầu tiên là số nguyên tố để khởi tạo max,
 *              tiếp tục duyệt và cập nhật nếu gặp số nguyên tố lớn hơn.
 * Input      : result (int&) – tham chiếu nhận kết quả nếu tìm thấy
 * Output     : true nếu tìm thấy (result được gán), false nếu không có số nguyên tố
 */
bool cArray::findMaxPrime(int& result) const
{
    bool found = false;
    for (const int& val : arr)
    {
        if (isPrime(val))
        {
            if (!found || val > result)
                result = val;
            found = true;
        }
    }
    return found;
}

// ===============================================================================
// SẮP XẾP
// ===============================================================================

/* Phương thức: Sắp xếp mảng tăng dần bằng thuật toán Selection Sort.
 * Giải thuật : Chia mảng thành phần đã sắp (trái) và chưa sắp (phải).
 *   - Mỗi vòng lặp ngoài (i = 0..n-2): tìm chỉ số minIdx của phần tử
 *     nhỏ nhất trong đoạn [i+1, n-1].
 *   - Nếu arr[minIdx] < arr[i]: hoán đổi arr[minIdx] và arr[i].
 *   - Sau mỗi vòng lặp, arr[i] là phần tử nhỏ nhất còn lại → đưa vào đúng vị trí.
 * Input      : Không có
 * Output     : arr được sắp xếp tăng dần
 */
void cArray::sapXepTang()
{
    size_t n = arr.size();
    for (size_t i = 0; i < n - 1; ++i)
    {
        size_t minIdx = i;
        for (size_t j = i + 1; j < n; ++j)
            if (arr[j] < arr[minIdx])
                minIdx = j;
        if (minIdx != i)
            swap(arr[minIdx], arr[i]);
    }
}

/* Phương thức: Sắp xếp mảng giảm dần bằng thuật toán Selection Sort.
 * Giải thuật : Tương tự sapXepTang nhưng mỗi vòng lặp tìm chỉ số maxIdx
 *              của phần tử lớn nhất trong đoạn [i+1, n-1] thay vì nhỏ nhất.
 * Input      : Không có
 * Output     : arr được sắp xếp giảm dần
 */
void cArray::sapXepGiam()
{
    size_t n = arr.size();
    for (size_t i = 0; i < n - 1; ++i)
    {
        size_t maxIdx = i;
        for (size_t j = i + 1; j < n; ++j)
            if (arr[j] > arr[maxIdx])
                maxIdx = j;
        if (maxIdx != i)
            swap(arr[maxIdx], arr[i]);
    }
}

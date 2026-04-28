#include <iostream>
#include "cArray.h"

using namespace std;

int main()
{
    cArray a;

    cout << "=== TAO MANG NGAU NHIEN ===\n";
    a.random();
    a.xuat();

    // ===== Tìm kiếm / Kiểm tra ======================

    int freq = a.findFrequency();
    cout << "So ban tim xuat hien " << freq << " lan trong mang.\n";

    cout << (a.check() ? "Mang duoc sap xep tang dan.\n"
                       : "Mang khong duoc sap xep tang dan.\n");

    int minOdd;
    if (a.findMinOdd(minOdd))
        cout << "So le nho nhat trong mang: " << minOdd << "\n";
    else
        cout << "Mang khong co so le.\n";

    int maxPrime;
    if (a.findMaxPrime(maxPrime))
        cout << "So nguyen to lon nhat trong mang: " << maxPrime << "\n";
    else
        cout << "Mang khong co so nguyen to.\n";

    // ===== Sắp xếp ==================================

    cout << "\n=== SAP XEP TANG DAN (Selection Sort) ===\n";
    a.sapXepTang();
    a.xuat();

    cout << "\n=== SAP XEP GIAM DAN (Selection Sort) ===\n";
    a.sapXepGiam();
    a.xuat();

    return 0;
}

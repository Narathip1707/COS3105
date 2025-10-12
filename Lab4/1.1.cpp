#include <iostream>
#include <algorithm>
#include <vector>
#include <thread>

using namespace std;

// ฟังก์ชันให้ thread ใช้ในการ sort array
void sort_array(vector<int>& arr) {
    sort(arr.begin(), arr.end());
}

int main() {
    vector<int> numbers = {5, 4, 3, 2, 1};

    cout << "Before sorting: ";
    for (int num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    // สร้าง thread ให้ทำการ sort
    thread t(sort_array, ref(numbers));
        
    // รอ thread ทำงานเสร็จ
    t.join();

    cout << "After sorting:  ";
    for (int num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}
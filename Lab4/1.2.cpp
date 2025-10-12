#include <iostream>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

const int KEY = 3;  // กำหนด shift สำหรับ Caesar Cipher

// โครงสร้างส่งข้อมูลระหว่าง main กับ thread
struct Message {
    string encrypted; // ข้อความที่เข้ารหัส
    string decrypted; // ข้อความถอดรหัส
    int key;
};

// ฟังก์ชันถอดรหัส (Thread ทำงาน)
void decrypt_thread(Message* msg) {
    cout << "Decoding . . ." << endl;
    this_thread::sleep_for(chrono::seconds(1));

    for (char c : msg->encrypted) {
        if (c >= 'A' && c <= 'Z') {
            msg->decrypted += char((c - 'A' - msg->key + 26) % 26 + 'A');
        } else if (c >= 'a' && c <= 'z') {
            msg->decrypted += char((c - 'a' - msg->key + 26) % 26 + 'a');
        } else {
            msg->decrypted += c; // ถ้าไม่ใช่ตัวอักษรให้คงไว้
        }
    }
}

// ฟังก์ชันเข้ารหัส (Thread ทำงาน)
void encrypt_thread(Message* msg, const string& text) {
    cout << "Encoding . . ." << endl;
    this_thread::sleep_for(chrono::seconds(1));
    
    for (char c : text) {
        if (c >= 'A' && c <= 'Z') {
            msg->encrypted += char((c - 'A' + msg->key) % 26 + 'A');
        } else if (c >= 'a' && c <= 'z') {
            msg->encrypted += char((c - 'a' + msg->key) % 26 + 'a');
        } else {
            msg->encrypted += c;
        }
    }
}

int main() {
    Message msg;
    string text;

    cout << "Enter message: ";
    getline(cin, text);

    msg.key = KEY;

    // สร้าง Thread เพื่อเข้ารหัส
    thread encrypt_t(encrypt_thread, &msg, ref(text));
    
    // รอให้ Encryption Thread ทำงานเสร็จ
    encrypt_t.join();

    cout << "Encryption message: " << msg.encrypted << endl;

    // สร้าง Thread เพื่อถอดรหัส
    thread decrypt_t(decrypt_thread, &msg);

    // รอให้ Decryption Thread ทำงานเสร็จ
    decrypt_t.join();

    // main แสดงผลลัพธ์ที่ได้จาก Thread
    cout << "Decryption message: " << msg.decrypted << endl;

    return 0;
}
#include <Windows.h>
#include <string>
using namespace std;
void KeyDown(WORD vkCode) {
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;  // 虚拟键码
    SendInput(1, &input, sizeof(INPUT));
}

// 模拟按键释放
void KeyUp(WORD vkCode) {
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;
    input.ki.dwFlags = KEYEVENTF_KEYUP;  // 标记为释放
    SendInput(1, &input, sizeof(INPUT));
}

// 模拟按下并释放一个键（点击）
void PressKey(WORD vkCode, DWORD delay = 50) {
    KeyDown(vkCode);
    Sleep(delay);  // 按键按下的延迟（毫秒）
    KeyUp(vkCode);
}

// 模拟输入字符串（仅支持字母、数字、符号，需配合Shift）
void TypeString(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        WORD vkCode;
        bool needShift = false;

        // 确定字符对应的虚拟键码和是否需要Shift
        if (c >= 'a' && c <= 'z') {
            vkCode = 0x41 + (c - 'a');  // a-z对应VK_A(0x41)到VK_Z(0x5A)
        } else if (c >= 'A' && c <= 'Z') {
            vkCode = 0x41 + (c - 'A');
            needShift = true;  // 大写字母需要Shift
        } else if (c >= '0' && c <= '9') {
            vkCode = 0x30 + (c - '0');  // 0-9对应VK_0(0x30)到VK_9(0x39)
            // 数字键上方的符号（如!@#）需要Shift，这里简化处理纯数字
        } else {
            switch (c) {
                case ' ': vkCode = VK_SPACE; break;
                case '\n': vkCode = VK_RETURN; break;
                case '\t': vkCode = VK_TAB; break;
                case '.': vkCode = VK_OEM_PERIOD; break;
                default: continue;  // 其他字符需扩展处理
            }
        }

        // 若需要Shift，先按下Shift
        if (needShift) KeyDown(VK_SHIFT);
        // 按下并释放目标键
        PressKey(vkCode);
        // 释放Shift
        if (needShift) KeyUp(VK_SHIFT);

        Sleep(50);  // 字符间的延迟
    }
}
void Type(string a){
	TypeString(a.c_str());
} 

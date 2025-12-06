#include <Windows.h>

void KeyDown(WORD vkCode) {
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;
    input.ki.dwExtraInfo = GetMessageExtraInfo();
    SendInput(1, &input, sizeof(INPUT));
}

void KeyUp(WORD vkCode) {
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;
    input.ki.dwFlags = KEYEVENTF_KEYUP;
    input.ki.dwExtraInfo = GetMessageExtraInfo();
    SendInput(1, &input, sizeof(INPUT));
}

// 保持足够延迟，确保识别
void PressKey(WORD vkCode, DWORD delay = 150) {
    KeyDown(vkCode);
    Sleep(delay);
    KeyUp(vkCode);
    Sleep(80);
}

void PressTab(int count = 1) {
    for (int i = 0; i < count; i++) {
        PressKey(VK_TAB);
    }
}

void TypeString(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        WORD vkCode = 0;
        bool needShift = false;

        if (c >= 'a' && c <= 'z') {
            vkCode = 0x41 + (c - 'a');
        } else if (c >= 'A' && c <= 'Z') {
            vkCode = 0x41 + (c - 'A');
            needShift = true;
        } else if (c >= '0' && c <= '9') {
            vkCode = 0x30 + (c - '0');
        } else {
            switch (c) {
                case ' ': vkCode = VK_SPACE; break;
                case ';': vkCode = VK_OEM_1; break;
                case ',': vkCode = VK_OEM_COMMA; break;
                case '#': vkCode = 0x33; needShift = true; break; // 3+Shift = #
                case '<': vkCode = VK_OEM_COMMA; needShift = true; break; // 逗号+Shift = <
                case '>': vkCode = VK_OEM_PERIOD; needShift = true; break; // 句号+Shift = >
                // 重点修复：主键盘加号 = 等号键（VK_OEM_PLUS）+ Shift
                case '+': vkCode = VK_OEM_PLUS; needShift = true; break; 
                case '(': vkCode = 0x39; needShift = true; break; // 9+Shift = (
                case ')': vkCode = 0x30; needShift = true; break; // 0+Shift = )
                case '{': vkCode = VK_OEM_4; needShift = true; break; // [+Shift = {
                case '}': vkCode = VK_OEM_6; needShift = true; break; // ]+Shift = }
                default: 
                    cout << "未支持字符：" << c << "（ASCII：" << (int)c << "）" << endl;
                    continue;
            }
        }

        // 严格处理Shift，避免粘连
        if (needShift) {
            KeyDown(VK_SHIFT);
            Sleep(50);
        }
        PressKey(vkCode);
        if (needShift) {
            KeyUp(VK_SHIFT);
            Sleep(50);
        }
    }
}

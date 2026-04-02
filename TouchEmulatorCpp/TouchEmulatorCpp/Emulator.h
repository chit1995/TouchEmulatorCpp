// Copyright (c) 2026 chit1995
// Released under the MIT license
// https://opensource.org/licenses/mit-license.php

#pragma once
#include <windows.h>
#include <vector>

class Emulator {
public:
    Emulator();
    ~Emulator();

    // 初期化（タッチ注入の準備）
    bool Initialize(UINT32 maxContacts = 1);

    // タッチ操作のエミュレーション
    void TouchDown(LONG x, LONG y);
    void TouchMove(LONG x, LONG y);
    void TouchUp(LONG x, LONG y);

private:
    POINTER_TOUCH_INFO m_contact;
    bool m_isTouching;
};
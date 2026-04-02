// Copyright (c) 2026 chit1995
// Released under the MIT license
// https://opensource.org/licenses/mit-license.php

#pragma once
#include "Emulator.h"
#include <windows.h>

class HookHandler {
public:
    HookHandler();
    ~HookHandler();

    // フックの開始・停止
    bool InstallHooks();
    void UninstallHooks();

    // 外部（UIクラスなど）から状態を操作・参照する
    static void SetEnabled(bool enable) { m_enabled = enable; }
    static bool IsEnabled() { return m_enabled; }
    static void Toggle() { m_enabled = !m_enabled; }

private:
    // フックプロシージャ（staticである必要がある）
    static LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam);


    // インスタンスとして保持
    Emulator m_emulator;

    // 右クリック中かどうかの状態管理
    bool m_isRightButtonDown = false;

    ULONGLONG m_lastDownTime = 0;
    POINT m_startPos = { 0, 0 };    // 押し下げ開始位置（微動検知用）

    static HHOOK hKeyHook;
    static HHOOK hMouseHook;
    static bool m_enabled;     // 機能のON/OFF
    static HookHandler* pInstance; // プロシージャ内からメンバにアクセス用
};
// Copyright (c) 2026 chit1995
// Released under the MIT license
// https://opensource.org/licenses/mit-license.php

#include "HookHandler.h"
#include "TaskMenu.h"
#include <iostream>

// 静的メンバの初期化
HHOOK HookHandler::hKeyHook = NULL;
HHOOK HookHandler::hMouseHook = NULL;
bool HookHandler::m_enabled = false;
HookHandler* HookHandler::pInstance = nullptr;

HookHandler::HookHandler() {
    pInstance = this;
}

HookHandler::~HookHandler() {
    UninstallHooks();
}

bool HookHandler::InstallHooks() {
    // 1. エミュレータの初期化（タッチ注入の準備）
    if (!m_emulator.Initialize()) {
        return false;
    }

    HINSTANCE hInst = GetModuleHandle(NULL);

    // 低レベルキーボードフック
    hKeyHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, hInst, 0);
    // 低レベルマウスフック
    hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, hInst, 0);

    return (hKeyHook && hMouseHook);
}

void HookHandler::UninstallHooks() {
    if (hKeyHook) {
        UnhookWindowsHookEx(hKeyHook);
        hKeyHook = NULL;
    }
    if (hMouseHook) {
        UnhookWindowsHookEx(hMouseHook);
        hMouseHook = NULL;
    }
}

// キーボードフックのロジック
// キーボードフックのロジック
LRESULT CALLBACK HookHandler::KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && pInstance) {
        KBDLLHOOKSTRUCT* pKey = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);

        // WM_KEYDOWN: キーが押されたときのみ判定
        if (wParam == WM_KEYDOWN && pKey->vkCode == VK_ESCAPE) {
            // 1. 状態を反転
            m_enabled = !m_enabled;

            // 2. UI(TaskMenu)側に通知してアイコンやメニューを更新させる
            // TaskMenuのウィンドウハンドル(m_hWnd)に対してコマンドを送る
            // ID_TRAY_START / ID_TRAY_STOP を再利用すると楽です
            HWND targetWnd = FindWindow(L"TaskMenuClass", NULL);
            if (targetWnd) {
                PostMessage(targetWnd, WM_COMMAND, m_enabled ? ID_TRAY_START : ID_TRAY_STOP, 0);
            }

            return 1; // Escキー自体の入力を食いつぶす（他のアプリに伝えない）
        }
    }
    return CallNextHookEx(hKeyHook, nCode, wParam, lParam);
}

LRESULT CALLBACK HookHandler::MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && m_enabled) {
        MSLLHOOKSTRUCT* pMouse = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
        ULONGLONG now = GetTickCount64();

        if (!(pMouse->flags & LLMHF_INJECTED)) {
            // ここで pInstance->m_emulator を使ってエミュレート
            switch (wParam) {
            case WM_RBUTTONDOWN:
                pInstance->m_isRightButtonDown = true;
                pInstance->m_lastDownTime = now;       // インスタンスの変数に保存
                pInstance->m_startPos = pMouse->pt;    // 開始座標を保存
                pInstance->m_emulator.TouchDown(pMouse->pt.x, pMouse->pt.y);
                return 1;

            case WM_MOUSEMOVE:
                if (pInstance->m_isRightButtonDown) {
                    // 1. 遊び（長押し判定）を入れるならここ
                    LONG dist = abs(pMouse->pt.x - pInstance->m_startPos.x) + abs(pMouse->pt.y - pInstance->m_startPos.y);

                    if (dist > 10) {
                        // 2. マウスの現在地をそのままタッチとして送る
                        pInstance->m_emulator.TouchMove(pMouse->pt.x, pMouse->pt.y);
                    }

                    // 3. ★重要：ここでは return 1 しない。マウスカーソルを物理的に動かしておく
                    // これで「座標が戻る」ループが物理的に切れます。
                }
                break;

            case WM_RBUTTONUP:
                pInstance->m_isRightButtonDown = false;

                ULONGLONG duration = now - pInstance->m_lastDownTime;

                // 離した位置でUpを注入
                pInstance->m_emulator.TouchUp(pMouse->pt.x, pMouse->pt.y);

                // ここで duration を見れば、1秒以内のタップ(複数回)か
                // 2秒以上の長押しだったかをログ等で判定可能です。
                // (OS側は既にタッチ信号の長さから自動的に判断しています)
                return 1;
            }
        }
    }
    return CallNextHookEx(hMouseHook, nCode, wParam, lParam);
}

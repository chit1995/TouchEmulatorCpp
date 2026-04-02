// Copyright (c) 2026 chit1995
// Released under the MIT license
// https://opensource.org/licenses/mit-license.php


#include "TaskMenu.h"
#include "HookHandler.h"
#include <iostream>

TaskMenu::TaskMenu() : m_hWnd(NULL), m_isRunning(false), m_exitRequested(false) {
    ZeroMemory(&m_nid, sizeof(m_nid));
}

TaskMenu::~TaskMenu() {
    Shell_NotifyIcon(NIM_DELETE, &m_nid);
}

// 静的メンバ関数の実装
LRESULT CALLBACK TaskMenu::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    // 覚え込ませておいた「this」を取り出す
    TaskMenu* pThis = reinterpret_cast<TaskMenu*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

    if (pThis) {
        switch (uMsg) {
        case WM_TRAYICON:
            pThis->HandleTrayMessage(lParam);
            return 0;
        case WM_COMMAND:
            pThis->HandleCommand(wParam);
            return 0;
        }
    }
    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

bool TaskMenu::Initialize() {
    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = TaskMenu::WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"TaskMenuClass";
    RegisterClass(&wc);

    // 第9引数を NULL に。第12引数で this を渡すとより確実ですが、今回は直後の SetWindowLongPtr で対応
    m_hWnd = CreateWindowEx(0, wc.lpszClassName, L"HiddenWindow", 0, 0, 0, 0, 0,
        NULL, NULL, wc.hInstance, NULL);
    if (!m_hWnd) return false;

    SetWindowLongPtr(m_hWnd, GWLP_USERDATA, (LONG_PTR)this);

    // --- ここから下が漏れていました ---
    m_nid.cbSize = sizeof(NOTIFYICONDATA);
    m_nid.hWnd = m_hWnd;
    m_nid.uID = 1;
    m_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    m_nid.uCallbackMessage = WM_TRAYICON;
    m_nid.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    lstrcpy(m_nid.szTip, L"Control Service");

    return Shell_NotifyIcon(NIM_ADD, &m_nid);
}

void TaskMenu::UpdateStatus(bool running) {
    m_isRunning = running;
    // 必要ならここでチップヘルプ（マウスホバー時の文字）を更新
    lstrcpy(m_nid.szTip, m_isRunning ? L"Service: Running" : L"Service: Waiting");
    Shell_NotifyIcon(NIM_MODIFY, &m_nid);
}

void TaskMenu::HandleTrayMessage(LPARAM lParam) {
    if (lParam == WM_RBUTTONUP) {
        ShowPopupMenu();
    }
}

void TaskMenu::ShowPopupMenu() {
    HMENU hMenu = CreatePopupMenu();
    // メニュー項目の追加（省略）
    if (m_isRunning) {
        AppendMenu(hMenu, MF_STRING, ID_TRAY_STOP, L"Stop");
    }
    else {
        AppendMenu(hMenu, MF_STRING, ID_TRAY_START, L"Start");
    }
    AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
    AppendMenu(hMenu, MF_STRING, ID_TRAY_EXIT, L"Exit App");

    POINT pt;
    GetCursorPos(&pt);

    // --- ここが「フォーカス制御」の対象 ---
    // 1. 隠し窓を最前面にする（これがないとメニュー外クリックでメニューが閉じない）
    SetForegroundWindow(m_hWnd);

    // 2. メニューを表示。第6引数に「メッセージを受け取る窓(m_hWnd)」を指定
    TrackPopupMenu(hMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, m_hWnd, NULL);

    // 3. おまじない。Taskbarのバグ回避用。
    PostMessage(m_hWnd, WM_NULL, 0, 0);
    // ------------------------------------

    DestroyMenu(hMenu);
}

void TaskMenu::HandleCommand(WPARAM wParam) {
    switch (LOWORD(wParam)) {
    case ID_TRAY_START:
        HookHandler::SetEnabled(true); // フックロジックを有効化
        UpdateStatus(true);            // トレイアイコンの文字を "Running" に
        break;

    case ID_TRAY_STOP:
        HookHandler::SetEnabled(false); // フックロジックをスルー
        UpdateStatus(false);            // トレイアイコンの文字を "Waiting" に
        break;

    case ID_TRAY_EXIT:
        HookHandler::SetEnabled(false);
        m_exitRequested = true;
        PostQuitMessage(0);
        break;
    }
}

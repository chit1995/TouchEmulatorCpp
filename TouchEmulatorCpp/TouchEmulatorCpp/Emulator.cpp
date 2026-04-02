// Copyright (c) 2026 chit1995
// Released under the MIT license
// https://opensource.org/licenses/mit-license.php

#include "Emulator.h"

Emulator::Emulator() : m_isTouching(false) {
    ZeroMemory(&m_contact, sizeof(POINTER_TOUCH_INFO));
}

Emulator::~Emulator() {
    // もしタッチしたまま（押しっぱなし）の状態で破棄されるなら、
    // 最後に POINTER_FLAG_UP を投げて、OS側に「指を離した」と教える
    if (m_isTouching) {
        TouchUp(m_contact.pointerInfo.ptPixelLocation.x,
            m_contact.pointerInfo.ptPixelLocation.y);
    }
}

bool Emulator::Initialize(UINT32 maxContacts) {
    return InitializeTouchInjection(maxContacts, TOUCH_FEEDBACK_DEFAULT);
}

void Emulator::TouchDown(LONG x, LONG y) {
    m_contact.pointerInfo.pointerType = PT_TOUCH;
    m_contact.pointerInfo.pointerId = 0;          // ID 0固定
    m_contact.pointerInfo.ptPixelLocation.x = x;
    m_contact.pointerInfo.ptPixelLocation.y = y;
    m_contact.pointerInfo.pointerFlags = POINTER_FLAG_DOWN | POINTER_FLAG_INRANGE | POINTER_FLAG_INCONTACT;
    m_contact.touchFlags = TOUCH_FLAG_NONE;
    m_contact.touchMask = TOUCH_MASK_NONE;

    InjectTouchInput(1, &m_contact);
    m_isTouching = true;
}

void Emulator::TouchMove(LONG x, LONG y) {
    if (!m_isTouching) return;

    m_contact.pointerInfo.ptPixelLocation.x = x;
    m_contact.pointerInfo.ptPixelLocation.y = y;
    m_contact.pointerInfo.pointerFlags = POINTER_FLAG_UPDATE | POINTER_FLAG_INRANGE | POINTER_FLAG_INCONTACT;

    InjectTouchInput(1, &m_contact);
}

void Emulator::TouchUp(LONG x, LONG y) {
    if (!m_isTouching) return;

    m_contact.pointerInfo.ptPixelLocation.x = x;
    m_contact.pointerInfo.ptPixelLocation.y = y;
    m_contact.pointerInfo.pointerFlags = POINTER_FLAG_UP | POINTER_FLAG_INRANGE;

    InjectTouchInput(1, &m_contact);
    m_isTouching = false;
}
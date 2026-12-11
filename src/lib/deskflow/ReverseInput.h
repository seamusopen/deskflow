/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "deskflow/ProtocolUtil.h"

#include <array>
#include <cstdint>

namespace deskflow {

struct ReverseInput
{
  enum class Type : uint8_t
  {
    Start = 1,
    Stop,
    Move,
    Wheel,
    ButtonDown,
    ButtonUp,
    KeyDown,
    KeyRepeat,
    KeyUp
  };

  static constexpr char s_format[] = "DRVI%1i%2i%2i%2i%2i";

  Type type = Type::Stop;
  // Coordinates and deltas are signed. Key events carry ID, modifiers, button and repeat count.
  std::array<uint16_t, 4> values{};

  static ReverseInput position(Type type, int32_t x, int32_t y)
  {
    return {type, {static_cast<uint16_t>(x), static_cast<uint16_t>(y)}};
  }

  bool read(IStream *stream)
  {
    uint8_t code = 0;
    if (!ProtocolUtil::readf(stream, s_format + 4, &code, &values[0], &values[1], &values[2], &values[3])) {
      return false;
    }
    if (code < static_cast<uint8_t>(Type::Start) || code > static_cast<uint8_t>(Type::KeyUp)) {
      return false;
    }
    type = static_cast<Type>(code);
    return true;
  }

  void write(IStream *stream) const
  {
    ProtocolUtil::writef(stream, s_format, static_cast<int>(type), values[0], values[1], values[2], values[3]);
  }
};

} // namespace deskflow

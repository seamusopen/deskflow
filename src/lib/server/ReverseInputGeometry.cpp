/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "server/ReverseInputGeometry.h"

#include <algorithm>
#include <cstdlib>
#include <utility>

namespace {

QPoint clampToDisplay(const QRect &display, QPoint point)
{
  return {
      std::clamp(point.x(), display.left(), display.right()), std::clamp(point.y(), display.top(), display.bottom())
  };
}

} // namespace

namespace deskflow::server {

std::optional<QPoint> reverseInputEntryPoint(std::span<const QRect> displays, Direction clientEdge, QPoint point)
{
  using enum Direction;
  const bool horizontal = clientEdge == Left || clientEdge == Right;
  const bool leading = clientEdge == Right || clientEdge == Bottom;
  std::optional<QPoint> entry;
  std::pair<int, int> bestRank;

  for (const auto &display : displays) {
    if (display.isEmpty()) {
      continue;
    }
    auto candidate = clampToDisplay(display, point);
    if (horizontal) {
      candidate.setX(leading ? display.left() : display.right());
    } else {
      candidate.setY(leading ? display.top() : display.bottom());
    }
    // Preserve the position along the shared edge when possible, then choose the outermost display.
    const int distance = std::abs(horizontal ? candidate.y() - point.y() : candidate.x() - point.x());
    const int edge = horizontal ? candidate.x() : candidate.y();
    const auto rank = std::pair{distance, leading ? edge : -edge};
    if (!entry || rank < bestRank) {
      entry = candidate;
      bestRank = rank;
    }
  }
  return entry;
}

std::optional<QPoint>
moveReverseInputPointer(std::span<const QRect> displays, Direction clientEdge, QPoint point, QPoint delta)
{
  const auto destination = point + delta;
  if (std::ranges::any_of(displays, [destination](const auto &display) { return display.contains(destination); })) {
    return destination;
  }

  // Use the current row or column to distinguish crossing the shared edge from moving into a gap.
  const auto edge = reverseInputEntryPoint(displays, clientEdge, point);
  if (!edge) {
    return {};
  }
  using enum Direction;
  if ((clientEdge == Left && destination.x() > edge->x()) || (clientEdge == Right && destination.x() < edge->x()) ||
      (clientEdge == Top && destination.y() > edge->y()) || (clientEdge == Bottom && destination.y() < edge->y())) {
    return {};
  }

  const auto current = std::ranges::find_if(displays, [point](const auto &display) { return display.contains(point); });
  if (current != displays.end()) {
    return clampToDisplay(*current, destination);
  }
  return {};
}

} // namespace deskflow::server

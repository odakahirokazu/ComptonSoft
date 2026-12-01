/*************************************************************************
 *                                                                       *
 * Copyright (c) 2011 Hirokazu Odaka                                     *
 *                                                                       *
 * This program is free software: you can redistribute it and/or modify  *
 * it under the terms of the GNU General Public License as published by  *
 * the Free Software Foundation, either version 3 of the License, or     *
 * (at your option) any later version.                                   *
 *                                                                       *
 * This program is distributed in the hope that it will be useful,       *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 * GNU General Public License for more details.                          *
 *                                                                       *
 * You should have received a copy of the GNU General Public License     *
 * along with this program.  If not, see <http://www.gnu.org/licenses/>. *
 *                                                                       *
 *************************************************************************/

#include "GainFunctionTable.hh"
#include "CSException.hh"
#include <algorithm>
#include <cmath>
#include <limits>

namespace comptonsoft {

GainFunctionTable::GainFunctionTable()
  : x_{0.0, 1.0},
    y_{0.0, 1.0}
{
}

GainFunctionTable::GainFunctionTable(const std::vector<double>& x, const std::vector<double>& y)
{
  set(x, y);
}

GainFunctionTable::~GainFunctionTable() = default;

double GainFunctionTable::RangeMin() const
{
  return -std::numeric_limits<double>::max();
}

double GainFunctionTable::RangeMax() const
{
  return +std::numeric_limits<double>::max();
}

void GainFunctionTable::set(const std::vector<double>& x, const std::vector<double>& y)
{
  // 表の形の確認: 2 点以上、原点から始まり、x は単調増加
  if (x.size() < 2 || x.size() != y.size()) {
    throw CSException("GainFunctionTable: the table needs two or more points and the same size of x and y");
  }
  if (x.front() != 0.0 || y.front() != 0.0) {
    throw CSException("GainFunctionTable: the table must start at (0, 0)");
  }
  for (std::size_t i = 1; i < x.size(); i++) {
    if (!(x[i] > x[i - 1])) {
      throw CSException("GainFunctionTable: x must increase strictly");
    }
  }
  x_ = x;
  y_ = y;
}

double GainFunctionTable::eval(double x) const
{
  if (std::isnan(x)) {
    return std::numeric_limits<double>::quiet_NaN();
  }
  // 負の側は奇関数として折り返す
  if (x < 0.0) {
    return -eval(-x);
  }

  // x を含む区間を探す (表の上端より上は最後の区間で外挿)
  const auto upper = std::upper_bound(x_.begin(), x_.end(), x);
  std::size_t index = static_cast<std::size_t>(upper - x_.begin());
  index = std::clamp<std::size_t>(index, 1, x_.size() - 1);
  const double fraction = (x - x_[index - 1]) / (x_[index] - x_[index - 1]);
  return y_[index - 1] + fraction * (y_[index] - y_[index - 1]);
}

} /* namespace comptonsoft */

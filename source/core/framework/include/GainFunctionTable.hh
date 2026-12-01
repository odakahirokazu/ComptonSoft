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

#ifndef COMPTONSOFT_GainFunctionTable_H
#define COMPTONSOFT_GainFunctionTable_H 1

#include "VGainFunction.hh"
#include <vector>

namespace comptonsoft {

/**
 * A gain correction function given by a table (x, y) with linear interpolation.
 * The table must start at (0, 0) and x must increase strictly.
 * - x < 0: odd extension, eval(x) = -eval(-x), so that noise around zero is not biased.
 * - x > the last point: linear extrapolation with the last segment.
 * The default table is the identity, (0, 0)-(1, 1).
 *
 * @date 2026-11-27
 */
class GainFunctionTable : public VGainFunction
{
public:
  GainFunctionTable();
  /**
   * @brief Construct from a table.
   * @param x abscissa (e.g., PHA), strictly increasing, x[0] = 0.
   * @param y ordinate (e.g., charge), y[0] = 0.
   */
  GainFunctionTable(const std::vector<double>& x, const std::vector<double>& y);
  virtual ~GainFunctionTable();

  GainFunctionTable(const GainFunctionTable&) = default;
  GainFunctionTable(GainFunctionTable&&) = default;
  GainFunctionTable& operator=(const GainFunctionTable&) = default;
  GainFunctionTable& operator=(GainFunctionTable&&) = default;

  double RangeMin() const override;
  double RangeMax() const override;

  /**
   * @brief Evaluate the table by linear interpolation.
   * @param x abscissa.
   * @return double interpolated value (odd extension for x < 0, linear extrapolation above the table).
   */
  double eval(double x) const override;

  /**
   * @brief Set the table.
   * @param x abscissa, strictly increasing, x[0] = 0.
   * @param y ordinate, y[0] = 0.
   */
  void set(const std::vector<double>& x, const std::vector<double>& y);

private:
  std::vector<double> x_;
  std::vector<double> y_;
};

} /* namespace comptonsoft */

#endif /* COMPTONSOFT_GainFunctionTable_H */

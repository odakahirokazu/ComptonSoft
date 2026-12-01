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

#ifndef COMPTONSOFT_SimDetectorUnitNanoGRAMS_hh
#define COMPTONSOFT_SimDetectorUnitNanoGRAMS_hh 1
#include <limits>
#include <list>
#include "LArTPCDeviceSimulation.hh"
#include "RealDetectorUnitNanoGRAMS.hh"
#include "SimDetectorUnitLArTPCPixel.hh"
namespace comptonsoft {
class SimDetectorUnitNanoGRAMS : public RealDetectorUnitNanoGRAMS, public LArTPCDeviceSimulation
{
public:
  SimDetectorUnitNanoGRAMS();
  virtual ~SimDetectorUnitNanoGRAMS();

  void prepareForTimingProcess() override;
  void makeDetectorHitsAtTime(double time_triggered, int time_group) override;

private:
  void initializeEvent() override;

  double ChargeCollectionEfficiency(const PixelID& pixel, double x, double y, double z) const override;
  double WeightingPotential(const PixelID& pixel, double x, double y, double z);
  void buildWPMap() override;
  void buildWPMap(int nx, int ny, int nz, double pixel_factor = 1.0) override;
  void buildCCEMap() override;
  void buildCCEMap(int nx, int ny, int nz, double pixel_factor = 1.0) override;
  TH3D* getCCEMap() { return CCEMap_; }
  void setCCEMap(TH3D* h3) { CCEMap_ = h3; }
  TH3D* getWPMap() { return WPMap_; }
  void setWPMap(TH3D* h3) { WPMap_ = h3; }

  bool isCCEMapPrepared() override { return (getCCEMap() != 0); }
  bool isWPMapPrepared() { return (getWPMap() != 0); }
  bool isUsingSymmetry() const { return usingSymmetry_; }

protected:
  virtual DetectorHit_sptr generateHit(const DetectorHit& rawhit, const PixelID& pixel);
  void reconstruct(const DetectorHitVector& hitSignals, DetectorHitVector& hitsReconstructed) override;

  void mergeHits(std::list<DetectorHit_sptr>& hits) override;

  bool checkRange(const PixelID& pixel) const override;
  int IndexOfTable(const PixelID& pixel) const override;
  int SizeOfTable() const override;
  PixelID TableIndexToPixelID(int index) const override;
  void checkBranchingGamma();

private:
  void simulatePulseHeights() override;
  bool usingSymmetry_ = true;
  TH3D* CCEMap_;
  TH3D* WPMap_;
  double driftTimeFromDepth(double z) const;

  /**
   * @brief Determine the positions of the hits.
   *
   * With the timing process, the depth of each FEC is given by its trigger time (as the data).
   * Without it, each hit keeps its own depth (local z of the simulation), not the depth of the FEC.
   *
   * @param hits hits whose positions are set
   */
  void determinePosition(DetectorHitVector& hits) const override;

  double arrivalTime(const DetectorHit& hit) const;
  int FECOfPixel(const PixelID& pixel) const;

  /**
   * @brief Event start time recovered from hits that were made by the timing process and read again (e.g. from a
   * hittree by ReadHitTreeAsDetectorHits), where prepareForTimingProcess() is not called.
   *
   * A hit made by the timing process has the trigger time of its FEC (arrival time at the anode), which differs from its
   * real time by the drift time. Without the timing process the trigger time of a hit is its real time. If at least one
   * triggered hit has a trigger time different from its real time, the earliest real time of the hits with an energy
   * deposit is returned; otherwise NaN (the depth is then taken from the hits, as without the timing process).
   *
   * @param hits hits of the event in this detector unit
   * @return event start time, or NaN
   */
  double eventStartTimeFromTriggeredHits(const DetectorHitVector& hits) const;

  void mergeHitsIfArrivalCoincident(double time_width, std::list<DetectorHit_sptr>& hits);

  double eventStartTime_ = std::numeric_limits<double>::quiet_NaN();
};

inline bool SimDetectorUnitNanoGRAMS::checkRange(const PixelID& pixel) const
{
  return (0 <= pixel.X() && pixel.X() < getNumPixelX() && 0 <= pixel.Y() && pixel.Y() < getNumPixelY());
}

inline int SimDetectorUnitNanoGRAMS::IndexOfTable(const PixelID& pixel) const
{
  return pixel.X() + getNumPixelX() * pixel.Y();
}

inline int SimDetectorUnitNanoGRAMS::SizeOfTable() const
{
  return getNumPixelX() * getNumPixelY();
}

inline PixelID SimDetectorUnitNanoGRAMS::TableIndexToPixelID(int index) const
{
  const int nx = getNumPixelX();
  return PixelID(index % nx, index / nx);
}

// using SimDetectorUnitNanoGRAMS = SimDetectorUnitNanoGRAMS;
} // namespace comptonsoft
#endif
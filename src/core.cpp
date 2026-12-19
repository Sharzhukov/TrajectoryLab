//  core.cpp (TrajectoryLab)
//  TrajectoryLab — A cross-platform 2D projectile motion simulator trajectory.
//
//  Copyright (C) 2026 Alexander Sharzhukov
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include <trajectory/core.hpp>
#include <cmath>

namespace trajectory {
    Trajectory::Trajectory() {
        m_startValueSpeed = 20.0f;
        m_startValueCorner = 45.0f;
        m_startValueHeight = 0.0f;
        m_startValueDropSpeed = 9.81f;

        m_timeSpeed = 0.0f;
        m_valueRadCorner = f_calcValueRadCorner(m_startValueCorner);
        m_pairSpeed = f_calcValueSpeed(m_startValueSpeed);
        m_valueVerticalSpeed_timeSpeed = f_calcValueVerticalSpeed_timeSpeed(m_timeSpeed);
        m_pairCords = f_calcValueCoord_timeSpeed();
        m_valueFullSpeed = f_calcValueFullSpeed_timeSpeed();
    }

    void Trajectory::f_setStartValueSpeed(float valueSpeed) {
        m_startValueSpeed = valueSpeed;
        m_pairSpeed = f_calcValueSpeed(valueSpeed);
        m_valueVerticalSpeed_timeSpeed = f_calcValueVerticalSpeed_timeSpeed(m_timeSpeed);
        m_pairCords = f_calcValueCoord_timeSpeed();
        m_valueFullSpeed = f_calcValueFullSpeed_timeSpeed();
    }
    void Trajectory::f_setStartValueCorner(float valueCorner) {
        m_startValueCorner = valueCorner;
        m_valueRadCorner = f_calcValueRadCorner(valueCorner);
        m_pairSpeed = f_calcValueSpeed(m_startValueSpeed);
        m_valueVerticalSpeed_timeSpeed = f_calcValueVerticalSpeed_timeSpeed(m_timeSpeed);
        m_pairCords = f_calcValueCoord_timeSpeed();
        m_valueFullSpeed = f_calcValueFullSpeed_timeSpeed();
    }
    void Trajectory::f_setStartValueHeight(float valueHeight) {
        m_startValueHeight = valueHeight;
        m_pairCords = f_calcValueCoord_timeSpeed();
    }
    void Trajectory::f_setStartValueDropSpeed(float valueDropSpeed) {
        m_startValueDropSpeed = valueDropSpeed;
        m_valueVerticalSpeed_timeSpeed = f_calcValueVerticalSpeed_timeSpeed(m_timeSpeed);
        m_pairCords = f_calcValueCoord_timeSpeed();
        m_valueFullSpeed = f_calcValueFullSpeed_timeSpeed();
    }

    //private calc
    float Trajectory::f_calcValueRadCorner(float valueCorner) {
        const float kPI = 3.14159265358979323846f;
        return (valueCorner * (kPI / 180.0f));
    }

    Trajectory::PairSpeed Trajectory::f_calcValueSpeed(float valueSpeed) {
        if (m_startValueCorner == kMAX_VALUECORNER) {
            return {0.0f, valueSpeed};
        }

        return {(valueSpeed * std::cos(m_valueRadCorner)), (valueSpeed * std::sin(m_valueRadCorner))};
    }

    float Trajectory::f_calcValueVerticalSpeed_timeSpeed(float timeSpeed) {
        return (m_pairSpeed.m_valueVerticalSpeed - (m_startValueDropSpeed * timeSpeed));
    }

    Trajectory::PairCoords Trajectory::f_calcValueCoord_timeSpeed() {
        float tmp_valueCoordX_timeSpeed;
        float tmp_valueCoordY_timeSpeed;

        tmp_valueCoordX_timeSpeed = (m_pairSpeed.m_valueHorisontSpeed * m_timeSpeed);
        tmp_valueCoordY_timeSpeed = (m_startValueHeight + (m_pairSpeed.m_valueVerticalSpeed * m_timeSpeed) -
            (m_startValueDropSpeed * ((m_timeSpeed * m_timeSpeed) / 2.0f)));

        return {tmp_valueCoordX_timeSpeed, tmp_valueCoordY_timeSpeed};
    }

    float Trajectory::f_calcValueFullSpeed_timeSpeed() {
        return (std::sqrt((m_pairSpeed.m_valueHorisontSpeed * m_pairSpeed.m_valueHorisontSpeed) +
            (m_valueVerticalSpeed_timeSpeed * m_valueVerticalSpeed_timeSpeed)));
    }

    float Trajectory::f_calcValueFullFlightTime() {
        return ((m_pairSpeed.m_valueVerticalSpeed +
            std::sqrt((m_pairSpeed.m_valueVerticalSpeed * m_pairSpeed.m_valueVerticalSpeed) +
            (2.0f * m_startValueDropSpeed * m_startValueHeight))) / m_startValueDropSpeed);
    }
}

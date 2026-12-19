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

namespace trajectory {
    Trajectory::Trajectory() {
            m_startValueSpeed = 20.0f;
            m_startValueCorner = 45.0f;
            m_startValueHeight = 0.0f;
            m_startValueDropSpeed = 9.81f;
        }

    void Trajectory::f_setStartValueSpeed(float valueSpeed) {
        m_startValueSpeed = valueSpeed;
        m_pairSpeed = f_calcValueSpeed(valueSpeed);
        m_valueVerticalSpeed_timeSpeed = f_calcValueVerticalSpeed_timeSpeed(valueSpeed);
    }
    void Trajectory::f_setStartValueCorner(float valueCorner) {
        m_startValueCorner = valueCorner;
        m_valueRadCorner = f_calcValueRadCorner(valueCorner);
    }
    void Trajectory::f_setStartValueHeight(float valueHeight) { m_startValueHeight = valueHeight; }
    void Trajectory::f_setStartValueDropSpeed(float valueDropSpeed) { m_startValueDropSpeed = valueDropSpeed; }

    float Trajectory::f_getStartValueSpeed() { return m_startValueSpeed; }
    float Trajectory::f_getStartValueCorner() { return m_startValueCorner; }
    float Trajectory::f_getStartValueHeight() { return m_startValueHeight; }
    float Trajectory::f_getStartValueDropSpeed() { return m_startValueDropSpeed; }


    //private calc
    float Trajectory::f_calcValueRadCorner(float valueCorner) {
        return (valueCorner * static_cast<float>(std::numbers::pi / 180.0f));
    }

    PairSpeed Trajectory::f_calcValueSpeed(float valueSpeed) {
        return {(m_startValueSpeed * std::cos(m_valueRadCorner)), (m_startValueSpeed * std::sin(m_valueRadCorner))};
    }

    float Trajectory::f_calcValueVerticalSpeed_timeSpeed(float valueSpeed){
        return (m_ValueSpeed.m_valueVerticalSpeed - (m_startValueDropSpeed * m_timeSpeed));
    }

    PairCoords Trajectory::f_calcValueCoord_timeSpeed() {
        float tmp_valueCoordX_timeSpeed;
        float tmp_valueCoordY_timeSpeed;

        tmp_valueCoordX_timeSpeed = (m_pairSpeed.m_valueHorisontSpeed * m_timeSpeed);
        tmp_valueCoordY_timeSpeed = (m_startValueHeight + m_pairSpeed.m_valueVerticalSpeed *
            (m_timeSpeed - m_startValueCorner * ((m_timeSpeed * m_timeSpeed) / 2)));

        return {tmp_valueCoordX_timeSpeed, tmp_valueCoordY_timeSpeed};
    }

    float Trajectory::f_calcValueFullSpeed_timeSpeed() {
        return (std::sqrt((m_pairSpeed.m_valueHorisontSpeed * m_pairSpeed.m_valueHorisontSpeed) +
            (m_valueVerticalSpeed_timeSpeed * m_valueVerticalSpeed_timeSpeed)));
    }
}

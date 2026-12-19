//  core.hpp (TrajectoryLab)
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

#include <cstdint>
#include <trajectory/common.hpp>
#include <trajectory/core.hpp>

namespace trajectory {
    class Trajectory {
    private:
        //start var
        float m_startValueSpeed; //v0
        float m_startValueCorner; //a
        float m_startValueHeight; //h0
        float m_startValueDropSpeed; //g

        //diap const var
        const float kMAX_VALUESPEED = 100.0f;
        const float kMIN_VALUESPEED = 0.0f;
        const float kMAX_VALUECORNER = 90.0f;
        const float kMIN_VALUECORNERD = 0.0f;
        const float kMAX_VALUEHEIGHT = 100.0f;
        const float kMIN_VALUEHEIGHT = 0.0f;
        const float kMAX_VALUEDROPSPEED = 30.0f;
        const float kMIN_VALUEDROPSPEED = 0.1f;



        //calc grad & speed value
        float m_timeSpeed;

        float m_valueRadCorner;
        float f_calcValueRadCorner(float valueCorner);

        struct PairSpeed {
            float m_valueHorisontSpeed;
            float m_valueVerticalSpeed;
        };
        PairSpeed m_pairSpeed;
        PairSpeed f_calcValueSpeed(float valueSpeed);

        float m_valueVerticalSpeed_timeSpeed;
        float f_calcValueVerticalSpeed_timeSpeed(float valueSpeed);

        //Coordinates
        struct PairCoords {
            float m_valueCoordX_timeSpeed;
            float m_valueCoordY_timeSpeed;
        };
        PairCoords m_pairCords;
        PairCoords f_calcValueCoord_timeSpeed();

        float m_valueFullSpeed;
        float f_calcValueFullSpeed_timeSpeed();

    public:

        Trajectory();

        void f_setStartValueSpeed(float valueSpeed);
        void f_setStartValueCorner(float valueCorner);
        void f_setStartValueHeight(float valueHeight);
        void f_setStartValueDropSpeed(float valueDropSpeed);

        float f_getStartValueSpeed();
        float f_getStartValueCorner();
        float f_getStartValueHeight();
        float f_getStartValueDropSpeed();


    };
}

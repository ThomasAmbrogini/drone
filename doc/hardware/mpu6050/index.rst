==================================
MPU6050 (GY-521): IMU Reference
==================================

.. contents:: Table of Contents
   :depth: 2
   :local:

--------

Overview
========

The **MPU6050** is a 3-axis accelerometer and 3-axis gyroscope with an I2C
interface. The **GY-521** is the breakout board it is mounted on.

--------

Pinout
======

.. image:: MPU6050-V1.jpg
   :alt: GY-521 board pinout and dimensions

.. list-table::
   :widths: 20 80
   :header-rows: 1

   * - Pin
     - Function
   * - VCC
     - 5 V supply (the board has a 3.3 V regulator)
   * - GND
     - Ground
   * - SCL
     - I2C clock
   * - SDA
     - I2C data
   * - XDA, XCL
     - Auxiliary I2C bus, for an external sensor such as a magnetometer
   * - AD0
     - I2C address select: low or unconnected ``0x68``, high ``0x69``
   * - INT
     - Interrupt output

--------

Schematic
=========

.. image:: MPU6050-V1-SCH.jpg
   :alt: GY-521 board schematic

--------

References
==========

- `MPU-6000/MPU-6050 product specification`_
- `MPU-6000/MPU-6050 register map`_

.. _MPU-6000/MPU-6050 product specification: https://cdn.sparkfun.com/datasheets/Components/General%20IC/PS-MPU-6000A.pdf
.. _MPU-6000/MPU-6050 register map: https://cdn.sparkfun.com/datasheets/Sensors/Accelerometers/RM-MPU-6000A.pdf

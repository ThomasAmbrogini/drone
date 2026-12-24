========================
ICM-20689: IMU Reference
========================

6-axis IMU (accelerometer and gyroscope). Some GY-521 boards sold as
MPU6050 appear to carry this chip instead: their ``WHO_AM_I`` register
(``0x75``) returns ``0x98`` rather than ``0x68``.

See :doc:`../mpu6050/index` for the board pinout and schematic.

--------

References
==========

- `ICM-20689 datasheet`_ (specifications and register map)

.. _ICM-20689 datasheet: https://cdn.sparkfun.com/assets/7/5/4/3/1/ICM-20689-v2.2-002.pdf

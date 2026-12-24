=================
Coordinate Frames
=================

.. contents:: Table of Contents
   :depth: 3
   :local:

--------

Overview
========

Importance of the coordinate frames for a drone.

--------

How to reason on the rotation matrix formula
============================================

The rotation matrix formula (e.g., the 2D rotation matrix) that gives the
x' component of a vector after rotating the frame contains both the old x
component and the old y component:

x' = x·cos θ + y·sin θ

Graphically, each old component casts a shadow (projection) on the new
i' axis. The x component (along i) casts a shadow of length x·cos θ, and
the y component (along j) casts a shadow of length y·sin θ. x' is the sum
of the two. The y·sin θ term is the part of x' that comes from y. It is a
signed length, so it subtracts when the shadow points backwards along i'.

--------

References
==========

- `Rotation matrix derivation (step-by-step prove)`_
- `Linear transformations and matrices`_

.. _Rotation matrix derivation (step-by-step prove): https://www.youtube.com/watch?v=EZufiIwwqFA
.. _Linear transformations and matrices: https://www.youtube.com/watch?v=kYB8IZa5AuE&t=310s

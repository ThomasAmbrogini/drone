#!/bin/bash

nohup JLinkGDBServer -device stm32f446ze -endian little -if swd -speed 50000 1>/dev/null 2>&1 &


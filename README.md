# Drone

Quadcopter flight controller based on Zephyr RTOS, running on an STM32
Nucleo-F446ZE.

## Setup

```shell
west init -m https://github.com/ThomasAmbrogini/drone --mr main drone_workspace
cd drone_workspace
west update
```

## Build and flash

```shell
west build -b nucleo_f446ze drone/app
west flash
```

## Documentation

```shell
cd drone/doc
pip install -r requirements.txt
make html
```

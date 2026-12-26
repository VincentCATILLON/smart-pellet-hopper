# Hardware and assembly

The enclosure holds an **ESP32-C6-Zero** and a **VL53L5CX** breakout board. The assembled case measures approximately **33.4 × 39.8 × 18.5 mm**.

| Exploded view | Assembled view |
| :---: | :---: |
| [![Exploded enclosure showing the two boards and wiring](preview-opened.png)](preview-opened.png) | [![Assembled enclosure with the sensor opening and USB-C port](preview-closed.png)](preview-closed.png) |

### 3D printing

Print one of each part. Import the STL files in millimeters.

| Part | 3D model | Download |
| --- | --- | --- |
| Front cover with sensor opening | [front-wall.stl](front-wall.stl) | [Download front cover](https://raw.githubusercontent.com/VincentCATILLON/smart-pellet-hopper/main/packages/hardware/front-wall.stl) |
| Center frame | [body.stl](body.stl) | [Download frame](https://raw.githubusercontent.com/VincentCATILLON/smart-pellet-hopper/main/packages/hardware/body.stl) |
| Rear cover | [back-wall.stl](back-wall.stl) | [Download rear cover](https://raw.githubusercontent.com/VincentCATILLON/smart-pellet-hopper/main/packages/hardware/back-wall.stl) |

### Soldering

The diagram shows the **underside** with the rear cover removed and the USB-C port on the right. Select the diagram for the original soldering layout. The I²C pins follow the [firmware configuration](../firmware/firmware/src/config/config.h).

<p align="center">
  <a href="components-soldering.png"><img src="wiring.svg" width="520" alt="ESP32-C6-Zero to VL53L5CX wiring: 3V3 to VIN, GND to GND, GPIO1 to SDA, GPIO2 to SCL"></a>
</p>

### Assembly

1. Check that the front opening lines up with the sensor and the side cutout lines up with the USB-C port before attaching the covers.
2. Route the wires under the partition. Check the readings with the [serial monitor](../firmware/README.md) before closing the case.
3. Mount the enclosure at the full level with the sensor facing down toward the center of the hopper.

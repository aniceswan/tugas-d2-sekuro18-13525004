# Tugas Day 2 SEKURO 18 - Destroyer II

## Identitas
| Field | Value |
|-------|-------|
| Nama  | Nabil Rabbani |
| NIM   | 13525004 |

## Deskripsi Program

Program ini merupakan implementasi sistem kendali dasar untuk robot Destroyer II menggunakan ROS2. Program terdiri dari 4 node yang saling berkomunikasi melalui topic-topic ROS2 untuk mensimulasikan inverse kinematics pada robot.

### Diagram Node-Topic

```
/drive_mode_destroyer ──► /drive_destroyer ──────┐
                                                  ▼
                                        /check_move_destroyer ──► /move_type ──────► /move_destroyer
                                                  ▲               /power_destroyer ──►
/auto_mode_destroyer ──► /autonomous_destroyer ──┘
```

### Node

1. **drive_mode_destroyer** (Publisher)
   - Menerima input keyboard dan mem-publish data `Twist` ke topic `/drive_destroyer`
   - Kontrol: Arrow keys (5 m/s), R/L (rotasi 1 rad/s), B (rem)

2. **auto_mode_destroyer** (Publisher)
   - Mem-publish data `Twist` ke topic `/autonomous_destroyer` secara random dengan frekuensi 2Hz

3. **check_move_destroyer** (Publisher-Subscriber)
   - Subscribe ke `/drive_destroyer` dan `/autonomous_destroyer`
   - Publish ke `/power_destroyer` (Twist) dan `/move_type` (String)
   - Input driver diprioritaskan

4. **move_destroyer** (Subscriber)
   - Subscribe ke `/power_destroyer` dan `/move_type`
   - Menampilkan tipe kendali aktif dan orientasi gerak robot
   - Menampilkan arah omni wheels (FL, FR, BL, BR)

## Dependencies

- ROS2 (Humble/Jazzy)
- `rclcpp`
- `geometry_msgs`
- `std_msgs`

## Cara Menjalankan

### Build
```bash
cd ~/ros2_ws
colcon build --packages-select destroyer
source install/setup.bash
```

### Jalankan Node Satu Per Satu
```bash
# Terminal 1
ros2 run destroyer move_destroyer

# Terminal 2
ros2 run destroyer check_move_destroyer

# Terminal 3
ros2 run destroyer auto_mode_destroyer

# Terminal 4
ros2 run destroyer drive_mode_destroyer
```

### Jalankan dengan Launch File (Bonus)
```bash
ros2 launch destroyer switch_on.launch.py
```

## Shortcut Keyboard (drive_mode_destroyer)

| Tombol | Fungsi |
|--------|--------|
| Arrow Up | Maju (5 m/s) |
| Arrow Down | Mundur (5 m/s) |
| Arrow Right | Geser Kanan (5 m/s) |
| Arrow Left | Geser Kiri (5 m/s) |
| B | Rem/Berhenti |
| R | Rotasi Kanan (1 rad/s) |
| L | Rotasi Kiri (1 rad/s) |

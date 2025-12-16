# ROS2 实验 4：TF 原理与实践 —— 乌龟跟随

## 🧭 一、实验目的

本实验旨在掌握 ROS2 中 **TF 坐标变换框架** 的基本原理与使用方法，通过在 `turtlesim` 仿真环境中实现 **两只乌龟的跟随控制**，理解坐标系广播、监听与变换的实际应用。

---

## 🧩 二、实验功能概述

实验创建两只乌龟：

* `turtle1`：由键盘控制移动；
* `turtle2`：通过 TF2 获取两者的相对位置与朝向信息，自动移动以跟随 `turtle1`。

实现的功能包括：

1. 调用 `/spawn` 服务生成第二只乌龟；
2. 通过 TF 广播器（`tf_broadcaster`）实时发布 `turtle1` 与 `turtle2` 的坐标变换；
3. 通过 TF 监听器（`tf_listener`）获取两者的相对坐标关系；
4. 根据相对位置生成速度控制指令，驱动 `turtle2` 追随 `turtle1`。

---

## ⚙️ 三、系统结构与节点设计

### 1️⃣ 节点组成

| 节点名称             | 功能说明                        |
| ---------------- | --------------------------- |
| `/sim`           | `turtlesim_node`，仿真环境       |
| `/teleop_turtle` | 键盘控制节点                      |
| `/spawn_turtle`  | 生成第二只乌龟（`tf_spawn`）         |
| `/broadcaster1`  | 广播 `turtle1` 相对 world 的坐标变换 |
| `/broadcaster2`  | 广播 `turtle2` 相对 world 的坐标变换 |
| `/listener`      | 监听两只乌龟的相对变换并控制跟随            |

### 2️⃣ TF 坐标系结构

实验中建立的 TF 树为：

```
world
 ├── turtle1
 └── turtle2
```

系统通过 `tf_listener` 节点实时查询 `"turtle1"` 相对于 `"turtle2"` 的坐标变换，从而实现跟随。

---

## 🧱 四、主要实现步骤

### （1）创建功能包

```bash
cd ~/es_ws/src
ros2 pkg create turtle_follow --build-type ament_cmake --dependencies rclcpp tf2 tf2_ros geometry_msgs turtlesim
```

---

### （2）编写核心节点

#### ✅ ① 生成第二只乌龟：`tf_spawn.cpp`

调用 `/spawn` 服务创建 `turtle2`。

#### ✅ ② 坐标广播：`tf_broadcaster.cpp`

* 订阅每只乌龟的 `/pose` 话题；
* 将乌龟位置与朝向封装为 `TransformStamped`；
* 使用 `tf2_ros::TransformBroadcaster` 发布至 `/tf`。

通过 ROS2 参数指定乌龟名称（`turtle_name`）：

```bash
ros2 run turtle_follow tf_broadcaster --ros-args -p turtle_name:=turtle1
```

#### ✅ ③ 坐标监听与控制：`tf_listener.cpp`

* 使用 `tf2_ros::Buffer` 与 `tf2_ros::TransformListener` 监听坐标关系；
* 调用 `lookupTransform("turtle2", "turtle1", rclcpp::Time(0))`；
* 根据相对坐标计算角速度与线速度：
  
  $\omega = 4.0 \times \arctan\left(\frac{y}{x}\right)$

  $v = 0.5 \times \sqrt{x^2 + y^2}$
* 发布 `/turtle2/cmd_vel` 控制 `turtle2` 跟随。

---

### （3）创建启动文件

`launch/turtle_follow.launch.py`

```python
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package='turtlesim', executable='turtlesim_node', name='sim'),
        Node(package='turtle_follow', executable='tf_spawn', name='spawn_turtle'),
        Node(package='turtle_follow', executable='tf_broadcaster', name='broadcaster1',
             parameters=[{'turtle_name': 'turtle1'}]),
        Node(package='turtle_follow', executable='tf_broadcaster', name='broadcaster2',
             parameters=[{'turtle_name': 'turtle2'}]),
        Node(package='turtle_follow', executable='tf_listener', name='listener'),
    ])
```

---

### （4）修改 CMakeLists.txt

```cmake
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)
```

重新编译：

```bash
cd ~/es_ws
colcon build
source install/setup.bash
```

---

## 🚀 五、运行方法

1. 启动实验环境：

   ```bash
   ros2 launch turtle_follow turtle_follow.launch.py
   ```
2. 打开新终端，运行键盘控制：

   ```bash
   ros2 run turtlesim turtle_teleop_key
   ```
3. 通过方向键控制 `turtle1`，观察 `turtle2` 自动跟随。

---

## 🧠 六、验证与调试

### 🔍 检查 TF 树：

```bash
ros2 run tf2_tools view_frames
```

生成 `frames.pdf` 文件，查看坐标系结构。

### 🔍 查看坐标变换：

```bash
ros2 run tf2_ros tf2_echo turtle2 turtle1
```

---

from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package='turtlesim', executable='turtlesim_node', name='sim'),
        Node(package='turtle_follow', executable='tf_spawn', name='spawn_turtle'),
        Node(
            package='turtle_follow',
            executable='tf_broadcaster',
            name='broadcaster1',
            parameters=[{'turtle_name': 'turtle1'}]
        ),
        Node(
            package='turtle_follow',
            executable='tf_broadcaster',
            name='broadcaster2',
            parameters=[{'turtle_name': 'turtle2'}]
        ),
        Node(package='turtle_follow', executable='tf_listener', name='listener'),
    ])

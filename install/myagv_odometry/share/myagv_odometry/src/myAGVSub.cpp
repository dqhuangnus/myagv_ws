#include "myagv_odometry/myAGV.h"

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <boost/asio.hpp>
extern boost::asio::serial_port sp;
#include <iostream>
#include <cstring> 
#include <thread>
#include <chrono>

double linearX = 0.0;
#include <csignal>
std::shared_ptr<MyAGV> g_node;
void sigintHandler(int sig)
{
    fprintf(stderr, "SIGINT caught, stopping motors\n");
    if (g_node) {
        for (int i = 0; i < 10; ++i) {
            g_node->writeSpeed(0, 0, 0);
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
        }
    }
    rclcpp::shutdown();
}
double linearY = 0.0;
double angularZ = 0.0;

//using namespace std;

void cmdCallback(const geometry_msgs::msg::Twist::SharedPtr msg)
{
    linearX = msg->linear.x;
    linearY = msg->linear.y;
    angularZ = msg->angular.z;
    //RCLCPP_INFO(rclcpp::get_logger("myagv_odometry_node"), "cmdCallback: linearX: %.2f, linearY: %.2f, angularZ: %.2f", linearX, linearY, angularZ);
}

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<MyAGV>("myagv_odometry_node");
    g_node = node;
    rclcpp::on_shutdown([](){
        if (g_node) {
            for (int i = 0; i < 10; ++i) {
                g_node->writeSpeed(0, 0, 0);
                std::this_thread::sleep_for(std::chrono::milliseconds(30));
            }
        }
        try { sp.close(); } catch (...) {}
    });

    if (!node->init()) {
        RCLCPP_ERROR(node->get_logger(), "myAGV initialized failed!");
        return 1;
    }
    RCLCPP_INFO(node->get_logger(), "myAGV initialized successful!");

    auto sub = node->create_subscription<geometry_msgs::msg::Twist>("cmd_vel", 50, cmdCallback);
    rclcpp::Rate loop_rate(100);

    while (rclcpp::ok()) {
        rclcpp::spin_some(node);
        node->writeSpeed(linearX, linearY, angularZ);
        node->execute(linearX, linearY, angularZ);
        loop_rate.sleep();
    }
    for (int i = 0; i < 5; ++i) {
        node->writeSpeed(0, 0, 0);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    for (int i = 0; i < 5; ++i) {
        node->writeSpeed(0, 0, 0);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    rclcpp::shutdown();
    return 0;
}
#include "point.hh"
#include <iostream>
#include <string>

Point::Point(std::string name, int x, int y, int height, char marker) {
    name_=name;
    x_coordinate_=x;
    y_coordinate_=y;
    height_=height;
    marker_=marker;
}

Point::~Point(){}


bool Point::is_point(const std::string name){
    if (name_ == name){
        return true;
    }
    return false;
}

void Point::print_name() const{
    std::cout << name_;
}

void Point::print_marker() const{
    std::cout << marker_;
}

std::string Point::get_name() const{
    return name_;
}

int Point::get_x() const{
    return x_coordinate_;
}

int Point::get_y() const{
    return y_coordinate_;
}

int Point::get_height() const{
    return height_;
}

bool Point::check_coordinates(int x, int y) const{
    if (x_coordinate_==x && y_coordinate_==y){
        return true;
    }
    return false;
}


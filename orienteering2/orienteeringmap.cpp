#include "orienteeringmap.hh"
#include <iostream>
#include <algorithm>
#include <utility>
#include <cmath>
#include <iomanip>

OrienteeringMap::OrienteeringMap(){
}

OrienteeringMap::~OrienteeringMap(){
}


void OrienteeringMap::set_map_size(int width, int height){

    map_width_=width;
    map_height_=height;
}


void OrienteeringMap::add_point(std::string name, int x, int y, int height, char marker){

    std::shared_ptr<Point> point = std::make_shared<Point>(name, x, y, height, marker);
    points_.push_back(point);
}


bool OrienteeringMap::connect_route(std::string from,
                    std::string to,
                    std::string route_name){

    std::shared_ptr<Point> first_point;
    std::shared_ptr<Point> second_point;

    /*Find the first point from the vector(points_). If found, check that vector is empty and add it
    to the vector that is route_name's(key) payload. Also check if the last object on the vector is
    the same Point as from_point. If it is the same, the point is not added to the vector.
    */
    for (auto first_point : points_){

        if (first_point->is_point(from)){

            if (data_[route_name].size() ==0 || !data_[route_name].back()->is_point(from)){

                data_[route_name].push_back(first_point);
            }

            //Find the second point and add it to the vector if found and return true.
            for (auto second_point : points_){

                if (second_point->is_point(to)){

                    data_[route_name].push_back(second_point);
                    return true;
                }
            }
        }
    }
    return false;
}


void OrienteeringMap::print_map() const{

    //Print the width of the map
    print_width();
    bool found;

    // print points to the map
    for (int y=1; y <= map_height_; ++y){

        if (y >= 10){
            std::cout << y << " ";

        }else{
            std::cout << " " << y << " ";
        }

        for (int x=1; x <= map_width_; ++x){

            std::shared_ptr<Point> point;
            found=false;

            //check if there is a point in points_ with same coordinates
            for (auto point : points_){

                if (point->check_coordinates(x,y)){
                    std::cout << " ";

                    point->print_marker();

                    std::cout << " ";
                    found=true;
                }
            }
            if (!found){
                std::cout << " . ";
            }
        }
        std::cout << std::endl;
    }
}


void OrienteeringMap::print_routes() const{

    std::cout << "Routes:" << std::endl;

    for (std::pair route : data_){
        std::cout << " - "<< route.first << std::endl;
    }
}


void OrienteeringMap::print_points() const{

    std::cout << "Points:" << std::endl;

    std::vector<std::shared_ptr<Point>> sorted_points = points_;

    //sort vector to alphabetical order. Asked ChatGPT how to sort vector to alphabetical order.
    std::sort(sorted_points.begin(), sorted_points.end(),
    [](const std::shared_ptr<Point>& p1, const std::shared_ptr<Point>& p2) {
        return p1->get_name() < p2->get_name();
    });

    std::shared_ptr<Point> point;

    for (auto point : sorted_points){

        std::cout << " - ";
        point->print_name();
        std::cout << " : ";
        point->print_marker();
        std::cout <<std::endl;
    }
}


void OrienteeringMap::print_route(const std::string& name) const{

    std::shared_ptr<Point> point;

    bool found = false;

    //go through the data_
    for (std::pair p : data_){

        if (p.first == name){
            found=true;

            //go through the vector and print point's names
            for (auto point : p.second){

                if (point == p.second.front()){

                    point->print_name();
                    std::cout <<std::endl;

                } else{

                    std::cout << " -> ";
                    point->print_name();
                    std::cout <<std::endl;
                }
            }
        }
    }
    if (!found){
        std::cout << "Error: Route named " << name <<
        " can't be found" << std::endl;
    }
}


void OrienteeringMap::route_length(const std::string& name) const{

    bool found = false;
    double length = 0;

    //go through the data_
    for (std::pair p : data_){

        if (p.first == name){
            found=true;

            //calculate the length between two points and add it to the overall length
            for (size_t i = 1; i < p.second.size(); ++i){

                int Dx = p.second[i]->get_x() - p.second[i-1]->get_x();
                int Dy = p.second[i]->get_y() - p.second[i-1]->get_y();
                length+=std::sqrt(pow(Dx,2)+pow(Dy,2));
            }
        }
    }
    if (!found){
        std::cout << "Error: Route named "<< name <<" can't be found" << std::endl;

    } else{
        std::cout << std::setprecision(2) <<"Route " << name << " length was " <<
        length << std::endl;
    }
}


void OrienteeringMap::greatest_rise(const std::string& point_name) const{

    int highest_rise = 0;

    bool found = false;
    std::vector<std::string> routes;
    std::shared_ptr<Point> point;

    //go through data_
    for (std::pair p: data_){

        int point1 = 0;
        int point2 = 0;

        //go through the vector containing points
        for (auto point : p.second){

            //if point's name is point_name, make point1 it's height.
            if (point->get_name() == point_name){

                point1 = point->get_height();
                found=true;

            //if point1 is not 0(the point_name is found) make point2 the point's height.
            } else if (point1 != 0){

                point2 = point->get_height();

                //if highest rise is the same as previously, add the routes name to the vector routes.
                if (point2-point1>0 && point2-point1 == highest_rise){

                    routes.push_back(p.first);

                //check if calculated rise is greater than previously
                } else if(point2-point1>0 && point2-point1 > highest_rise){

                    //if vector isn't empty, make it empty
                    if(routes.size() > 0){

                        routes.clear();
                    }
                    //add the route's name to the vector and update the highest_rise
                    highest_rise = point2-point1;
                    routes.push_back(p.first);

                    //if rise from poin1 to point2 is negative, break
                } else if(point2-point1 < 0){
                    break;
                }
            }
        }
    }
    //check that route rises and point was found
    if (highest_rise == 0 && found){

        std::cout << "No route rises after point " << point_name << std::endl;

    }else if (highest_rise > 0){

        std::cout << "Greatest rise after point " << point_name << ", " <<
        highest_rise << " meters, is on route(s):" << std::endl;

        for (auto i : routes){
            std::cout << " - " << i << std::endl;
        }
    } else{

        std::cout << "Error: Point named " << point_name << " can't be found"<< std::endl;
    }
}


void OrienteeringMap::print_width() const{

    std::cout << "  ";

    for (int x = 1; x <= map_width_; ++x){

        if (x+1 >= 10){

            std::cout<<" " << x;
        } else{

            std::cout<<" " << x << " ";
        }
    }
    std::cout << std::endl;
}

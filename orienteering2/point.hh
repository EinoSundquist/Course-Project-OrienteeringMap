/*
#############################################################################
# COMP.CS.110 Ohjelmointi 2: Tekniikat / Programming 2: Techniques          #
# Project: Suunnistus / Orienteering                                        #
# File: point.hh                                                            #
# Description: Datastructure that represents a point and handles simple     #
# functios regarding the point.                                             #
#                                                                           #
#############################################################################
*/

#ifndef POINT_HH
#define POINT_HH

#include <string>
#include <memory>
class Point
{
public:
    /*Constructor
    param string name: point's name
    param int x, y: point's x and y-coordinates
    param int height: point's height on the map
    param char marker: the point's marker
    */
    Point(std::string name, int x, int y, int height, char marker);

    //Deconstructor
    ~Point();

    //checks if given string name is name_ and returns true or false.
    bool is_point(const std::string name);

    //prints name_
    void print_name() const;

    //prints marker_
    void print_marker() const;

    //returns name_
    std::string get_name() const;

    //returns x_coordinate_
    int get_x() const;

    //returns y_coordinate_
    int get_y() const;

    //returns height_
    int get_height() const;

    /*returns true if given x and y numbers are the same as
    x_coordinate_ and y_coordinate_*/
    bool check_coordinates(int x, int y) const;

private:
    std::string name_;
    int x_coordinate_;
    int y_coordinate_;
    int height_;
    char marker_;
};

#endif // POINT_HH

/*
COMP.CS.110 Ohjelmointi 2: Tekniikat / Programming 2: Techniques
Projekti Suunnistusta / Orienteering

This progam reads a file and saves it's information in datastructue called OrienteeringMap
as map-structure that has a route's name as it's key and vector that has pointers to
Point-objects, as key's value. The program then asks the user for commands that are:
QUIT: quits the program
MAP: prints the map that has all the points
ROUTES: prints all the routes in alphabetical order.
ROUTE <route's name>: prints all the points that are in the route.
POINTS: prints all the points and their markers in alphabetical order.
LENGTH <route's name>: calculates and prints the length of the route.
RISE <point's name>: calculates and prints the greatest rise from the given point. Also prints
all the routes that have the greatest rise.

ChatGPT 4o-mini was used when making function OrienteeringMap::print_points. It was asked,
how to sort the vector in alphabetical order.

*/

#include "orienteeringmap.hh"
#include "parser.hh"
#include "cli.hh"
#include <iostream>


int main()
{
    std::shared_ptr<OrienteeringMap> routes(new OrienteeringMap);
    std::cout << "Input> ";
    std::string input;

    std::getline(std::cin, input);
    if( not read_input_from_file(input, routes) )
    {
        return EXIT_FAILURE;
    }
    Cli cli(routes);
    while( cli.exec_prompt() ){ }
    return EXIT_SUCCESS;
}



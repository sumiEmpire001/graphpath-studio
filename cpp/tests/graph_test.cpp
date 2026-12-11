#include "graphpath/graph.hpp"
#include <cassert>
int main(){graphpath::Graph g(true);assert(g.add_edge("home","campus",4));assert(g.add_edge("campus","library",2));assert(g.add_edge("home","library",9));graphpath::Path p;assert(g.shortest_path("home","library",p));assert(p.distance==6&&p.nodes.size()==3);assert(!g.add_edge("x","y",-1));assert(!g.shortest_path("missing","library",p));graphpath::Graph u(false);assert(u.add_edge("a","b",1));assert(u.shortest_path("b","a",p)&&p.distance==1);}

#pragma once
#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <map>
#include <queue>
#include <string>
#include <vector>
namespace graphpath {
struct Path { double distance; std::vector<std::string> nodes; };
class Graph {
 public:
 explicit Graph(bool directed=false):directed_(directed){}
 bool add_edge(const std::string& from,const std::string& to,double weight){
  if(from.empty()||to.empty()||from.size()>128||to.size()>128||!std::isfinite(weight)||weight<0)return false;
  edges_[from];edges_[to];edges_[from][to]=weight;if(!directed_)edges_[to][from]=weight;return true;
 }
 bool shortest_path(const std::string& source,const std::string& target,Path& out)const{
  if(!edges_.count(source)||!edges_.count(target))return false;
  typedef std::pair<double,std::string> Entry;
  std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry> > q;
  std::map<std::string,double> dist;std::map<std::string,std::string> parent;
  dist[source]=0;q.push(Entry(0,source));
  while(!q.empty()){
   Entry e=q.top();q.pop();if(e.first!=dist[e.second])continue;
   if(e.second==target){Path p;p.distance=e.first;std::string n=target;p.nodes.push_back(n);while(parent.count(n)){n=parent[n];p.nodes.push_back(n);}std::reverse(p.nodes.begin(),p.nodes.end());out=p;return true;}
   const std::map<std::string,double>& adj=edges_.find(e.second)->second;
   for(std::map<std::string,double>::const_iterator i=adj.begin();i!=adj.end();++i){double nd=e.first+i->second;if(!std::isfinite(nd))return false; if(!dist.count(i->first)||nd<dist[i->first]){dist[i->first]=nd;parent[i->first]=e.second;q.push(Entry(nd,i->first));}}
  }
  return false;
 }
 private: bool directed_;std::map<std::string,std::map<std::string,double> > edges_;
};
}

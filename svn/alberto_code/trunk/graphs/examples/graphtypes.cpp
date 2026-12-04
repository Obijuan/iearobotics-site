#include "graphtypes.h"

/********************************************
 ***********  SIMPLE GRAPH FUNCS ************
 ********************************************/

//!< Constructor for simple graphs. Weight is always one
template<> SimpleEdge::Edge(SimpleNode* node1, SimpleNode* node2, bool d){
		nodes = make_pair(node1,node2);
		directed=d;
		weight=1;
}

//! dist among two int nodes
template<> int SimpleNode::costTo(SimpleNode* dest){
		//this crazy thing is because windows does not like when I use fabs
	int aux = value-dest->value;
	if (aux < 0) return -aux;
	else return aux;
}


/********************************************
 ***********  POSES GRAPH FUNCS ************
 ********************************************/

//! dist among two Pose nodes
template<> double PoseNode::costTo(PoseNode* dest){
	return value.distTo(dest->value);
}


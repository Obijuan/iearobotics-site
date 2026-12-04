#ifndef __GRAPH_TYPES_H
#define __GRAPH_TYPES_H

#include "../src/node.h"
#include "../src/edge.h"
#include "../src/graph.h"
#include "../src/uninformedsearch.h"
#include "../src/dijkstrasearch.h"
#include "../src/astarsearch.h"
#include "../src/searcher.h"
#include "pose.h"


//!< Simple Graphs Typedefs
typedef Graph<int, int> SimpleGraph;
typedef Node<int, int> SimpleNode;
typedef Edge<int,int> SimpleEdge;
typedef Searcher<int, int> SimpleGraphSearcher;
typedef UninformedSearcher<int, int> UninformedSimpleGraphSearcher;
typedef DijkstraSearcher<int, int> DijkstraSimpleGraphSearcher;
typedef AstarSearcher<int, int> AstarSimpleGraphSearcher;


//!< Poses Graphs Typedefs
typedef Graph<Pose,double> PosesGraph;
typedef Node<Pose,double> PoseNode;
typedef Edge<Pose,double> CartesianEdge;
typedef Searcher<Pose, double> PosesGraphSearcher;
typedef UninformedSearcher<Pose,double> UninformedPosesSearcher;
typedef DijkstraSearcher<Pose,double> DijkstraPosesSearcher;
typedef AstarSearcher<Pose,double> AstarPosesSearcher;


#endif

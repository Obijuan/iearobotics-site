#ifndef __ASTAR_SEARCH_H
#define __ASTAR_SEARCH_H

#include "graph.h"
#include "node.h"
#include "edge.h"
#include "searcher.h"

#include <vector>
#include <set>


template<typename N , typename E>
class AstarSearcher: public Searcher<N,E>{

	enum {NON_VISITED=0, VISITED, DEATH};

	typedef Node<N,E> NODE;
	typedef Edge<N,E> EDGE;
	typedef Graph<N,E> GRAPH;

	class AuxObject{
		public:
			AuxObject(int s, E costTC, E costTG, NODE* comF=NULL){status=s; costToCome=costTC; minCostToGo=costTG; comingFrom=comF;}
			NODE* comingFrom;
			E costToCome;
			E minCostToGo;
			int status;
	};

	public:
		AstarSearcher(const E& z, const E& i):ZERO_COST(z),INFINITE_COST(i){this->graph=NULL;}
		AstarSearcher(GRAPH* g, const E& z, const E& i):ZERO_COST(z),INFINITE_COST(i){this->graph=g;}
		virtual ~AstarSearcher(){}

		/**
		 * Finds Path using the Dijkstra Algorithm between init Node and Goal Node
		 */
		bool findPath(NODE* initNode, NODE* goalNode){

			initialize();
			vector<NODE*> searchQueue;
			searchQueue.clear();
			NODE* currentNode;
			NODE* nextNode;

			E minCostToGo = initNode->costTo(goalNode);
			AuxObject* obj= (AuxObject*)initNode->object;
			obj->status=VISITED;
			obj->costToCome=ZERO_COST;
			obj->comingFrom=NULL;
			obj->minCostToGo=minCostToGo;
			searchQueue.push_back(initNode);


			while(!searchQueue.empty()){

				//cout << "Queue size " << searchQueue.size() << endl;
				currentNode=searchQueue.front(); //start searching with the first node -> FIFO
				((AuxObject*)currentNode->object)->status=DEATH; //once we take it we know it is optimal cost to come
				searchQueue.erase(searchQueue.begin()); //and erase it form the searching queue

				if (currentNode==goalNode){
					tracePath(initNode,goalNode);
					clean();
					return true; // YEHAA!! goal found
				}

				//else

				if (currentNode==NULL){
					cout << "AstarSearch: CurrentNode = NULL, this should never happen" << endl;
					continue;
				}
				set < pair < NODE* , EDGE* > > outNeig = currentNode->getOutgoing();
				//cout << "outN size " << outNeig.size() << endl;
				typename set< pair < NODE* , EDGE* > >::iterator out_it;
				//cout <<"1" << endl;
				for (out_it=outNeig.begin(); out_it!=outNeig.end(); out_it++){
					nextNode = (*out_it).first;
					EDGE* edg = (*out_it).second;

					//new nodes not yet visited
					AuxObject* obj = (AuxObject*)nextNode->object;
					//cout << "2" << endl;


					if ( (obj != NULL) && (obj->status == NON_VISITED)){
						//cout << "non visited node" << endl;
						obj->status=VISITED; // set as VISITED
						obj->comingFrom=currentNode; // for reconstructing this->path
						obj->costToCome=((AuxObject*)currentNode->object)->costToCome  + edg->getWeight();
						obj->minCostToGo=nextNode->costTo(goalNode);
						//cout << "Inserting New Node: " << *nextNode;
						djInsert(searchQueue,nextNode); // we add it, as it was NON_VISITED
					}

					//cout << "3" << endl;

					//nodes already visited but not yet death
					if ( (obj != NULL) && (obj->status == VISITED)){
						//if the cost to come throught this this->path is smaller
						E thisCostToCome = ((AuxObject*)currentNode->object)->costToCome  + edg->getWeight();
						if ( thisCostToCome < obj->costToCome ){
							obj->comingFrom=currentNode; // for reconstructing this->path
							obj->costToCome=thisCostToCome;
							//do not add it to the search queue because it was already there
							//cout << "Changing node pose " << endl;
							djSwap(searchQueue,nextNode); //and short it as it has changed the cost to come
						}
					}
				}
			}

			clean();
			return false; //OOPS! final Node not found
		}

		/**
		 * Initializes all AuxObjects from this->graph in order to perform a search
		 */
		void initialize()
		{
			typename set<NODE*>::iterator itn;
			for (itn=this->graph->nodes.begin();itn!=this->graph->nodes.end();itn++){
				if (*itn != NULL) {
					(*itn)->object = new AuxObject(NON_VISITED, INFINITE_COST, INFINITE_COST, NULL); //NOT VISITED, costToCome=INIFINITE_COST, coming_from=NULL
				}
			}

			this->graph->computeEdgesWeight();
		}

		/**
		 * Cleans the this->graph after performing a search
		 */
		void clean()
		{
			typename set<NODE*>::iterator itn;
			for (itn=this->graph->nodes.begin();itn!=this->graph->nodes.end();itn++){
				if ( (*itn) != NULL ){
					delete (AuxObject*)((*itn)->object);
				}
			}
		}

	protected:

	private:
		const E ZERO_COST; //!<Zero Cost of the Edge
		const E INFINITE_COST; //!<Infinite Cost of the Edge


		/**
		 * Inserts a Node in the Queue on its proper position
		 */
		void djInsert(vector<NODE*> & queue, NODE* nd){
			typename vector<NODE*>::iterator it;
			/*cout << "Search Queue: "<< endl;
			for (it=queue.begin(); it!= queue.end();it++){
				AuxObject* obj= (AuxObject*)(*it)->object;
				cout <<"Node: " << *(*it) << " with Cost " << obj->costToCome << endl;
			}

			{
				cout << "We want to insert Node: " << *nd;
				AuxObject* obj= (AuxObject*)nd->object;
				cout << " with cost " << obj->costToCome << endl;
			}*/

			for (it=queue.begin(); it!= queue.end();){
				AuxObject* obj= (AuxObject*)nd->object;
				AuxObject* obj1= (AuxObject*)(*it)->object;
				//Check if it must be inserted in the first place
				if ( (obj->costToCome + obj->minCostToGo) < (obj1->costToCome + obj1->minCostToGo) ){
					//cout << "insert element before Node " << *(*it) << endl;
					queue.insert(it,nd);
					return;
				}
				it++; //next element
				if (it == queue.end()) break; //we have arrived to the end, so end for loop
				AuxObject* obj2= (AuxObject*)(*(it))->object;

				//checke if it must be inserted in the middle
				if ( ((obj1->costToCome + obj1->minCostToGo) < (obj->costToCome + obj->minCostToGo))
				   && ((obj2->costToCome + obj2->minCostToGo) >= (obj->costToCome + obj->minCostToGo)))
				{
					//cout << "insert element before Node " << *(*it) << endl;
					queue.insert(it,nd);
					//INSERT IN A VECTOR AT POSE i+1
					return;
				}

			}

			//if not it means its greater than all so push back
			queue.push_back(nd);
			//cout << "insert at end " << queue.size() << endl;
		}

		/**
		 * Moves the position of a Node in the Queue to its proper position
		 */
		void djSwap(vector<NODE*> & queue, NODE* nd){
			//search the node in the queue and remove it
			for (unsigned int i=0;i<queue.size();i++){
				if (nd==queue[i]){
					queue.erase( queue.begin()+i );
					break;
				}
			}
			//insert it in the new and proper position
			djInsert(queue,nd);
		}

		/**
		 * Traces the this->path from goalNode to initNode.
		 * The search must be computed befofrehand
		 */
		void tracePath(NODE* initNode, NODE* goalNode){
			this->path.clear();
			if(goalNode->object==NULL){
				cout << "Error tracing this->path" << endl;
				return;
			}

			NODE* currNode;

			AuxObject* obj = (AuxObject*)(goalNode->object);
			this->path.push_back(goalNode); //begin with the final node

			while (obj->comingFrom!=initNode){ //until we arrive to the initNode
				currNode=obj->comingFrom; //previous step
				this->path.push_back(currNode); //add it to the this->path
				if(currNode->object==NULL){ //this should not happen
					cout << "Error tracing this->path" << endl;
					return;
				}
				obj=(AuxObject*)currNode->object;
			}

			this->path.push_back(initNode); //finally add the initNode
		}




};


#endif

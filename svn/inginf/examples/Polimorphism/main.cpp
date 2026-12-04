#include <vector>
#include "classes.h"

using namespace std;

int main(void){
	 vector<Base*> class_vector;

	 class_vector.push_back( new Descendant1() );
	 class_vector.push_back( new Descendant2() );
	 class_vector.push_back( new ShyDescendant() );

	 for (unsigned int i=0; i<class_vector.size();i++){
		  (class_vector[i])->say_hello();
	 }

	 return 0;
}

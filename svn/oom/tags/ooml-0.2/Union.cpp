#include <iostream>
#include <iomanip>
#include "Union.h"

using namespace std;

Union::Union(const AbstractObject& left, const AbstractObject& right)
{
    //cout << "//Union const, const ----" << endl;

    this->left= &left.clone();
    this->left->inc_refs();
    this->right=&right.clone();
    this->right->inc_refs();
}

Union::Union(AbstractObject& left, AbstractObject& right)
{
    //cout << "//Union var,var" << endl;

    //-- Depending on the obj's state, it will be cloned or linked
    if (left.copied_by_ref())
        this->left=&left;
    else {
        this->left=&(left.clone());

        //-- Check if the object is a candidate to be removed
        if (left.refs()==0) {
            //-- it can be removed... but only if it was dinamically created
            if (left.is_dynamic()) {
                left.freemem();  //-- Check its children
                delete(&left);
            }
        }
    }

    //-- The obj have a new reference pointing to it.
    this->left->inc_refs();

    //-- Depending on the obj's state, it will be cloned or linked
    if (right.copied_by_ref())
        this->right=&right;
    else {
        this->right=&(right.clone());

        //-- Check if the object is a candidate to be removed
        if (right.refs()==0) {
            //-- it can be removed... but only if it was dinamically created
            if (right.is_dynamic()) {
                right.freemem();  //-- Check its children
                delete(&right);
            }
        }
    }

     //-- The obj have a new reference pointing to it.
    this->right->inc_refs();

}

Union::Union(const AbstractObject& left, AbstractObject& right)
{
    //cout << "//Union const,var " << endl;

    this->left= &left.clone();
    this->left->inc_refs();
    if (left.refs()==0) {
            //-- it can be removed... but only if it was dinamically created
            if (left.is_dynamic()) {
                left.freemem();  //-- Check its children
                delete(&left);
            }
    }

    if (right.copied_by_ref())
        this->right=&right;
    else {
        this->right=&(right.clone());

        //-- Check if the object is a candidate to be removed
        if (right.refs()==0) {
            //-- it can be removed... but only if it was dinamically created
            if (right.is_dynamic()) {
                right.freemem();  //-- Check its children
                delete(&right);
            }
        }
    }

     //-- The obj have a new reference pointing to it.
    this->right->inc_refs();

}

Union::Union(AbstractObject& left, const AbstractObject& right)
{
    //cout << "//Union var,const " << endl;

    if (left.copied_by_ref())
        this->left=&left;
    else {
            this->left=&(left.clone());


            //-- Check if the object is a candidate to be removed
            if (left.refs()==0) {
                //-- it can be removed... but only if it was dinamically created
                if (left.is_dynamic()) {
                    left.freemem();  //-- Check its children
                    delete(&left);
                }
            }
            //-- The obj have a new reference pointing to it.
            this->left->inc_refs();
    }

    this->right=&right.clone();
    this->right->inc_refs();
    if (right.refs()==0) {
        if (right.is_dynamic()){
            right.freemem();
            delete(&right);
        }
    }

}

Union::~Union()
{
    freemem();
}


void Union::gen_scad(int indent) const
{
    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << fixed << setprecision(2);
    cout << "union() {" << endl;
    if (left) left->gen_scad(indent + 2);
    if (right) right->gen_scad(indent + 2);

    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << "}" << endl;
}


Union& Union::clone() const
{

    //cout << "//Union clone!" << endl;

    Union* u = new Union();
    u->set_dynamic(true);

    if (left) {
        u->left = &(left->clone());
        //-- Check if the object is a candidate to be removed
        if (left->refs()==0) {
            //-- it can be removed... but only if it was dinamically created
            if (left->is_dynamic()) {
                left->freemem();  //-- Check its children
                delete(left);
            }
        }
        u->left->inc_refs();
    }
    else
        u->left=0;

    if (right) {
        u->right = &(right->clone());
        //-- Check if the object is a candidate to be removed
        if (right->refs()==0) {
            //-- it can be removed... but only if it was dinamically created
            if (right->is_dynamic()) {
                right->freemem();  //-- Check its children
                delete(right);
            }
        }
        u->right->inc_refs();
    }
    else
        u->right=NULL;

    return *u;
}

Union& Union::duplicate() const
{

}

void Union::freemem() const
{
    //cout << "//Union destructor " << (is_dynamic() ? "(true)" : "(false)") << endl;

    //cout << "//    -Left ";
   // if (left)
        //cout << (left->is_dynamic() ? "(true)" : "(false)") << endl;
    //else
        //cout << "NULL" << endl;

    //cout << "//    -Right ";
    //if (right)
        //cout << (right->is_dynamic() ? "(true)" : "(false)") << endl;
    //else
        //cout << "NULL" << endl;

    if (left!=NULL && left->is_dynamic()) {
        left->freemem();
        delete left;
    }

    if (right!=NULL && right->is_dynamic()) {
        right->freemem();
        delete right;
    }
}

/**************** OPERATOR  + **********************/


Union& operator+(AbstractObject& left, AbstractObject& right)
{
    //cout << "//Operator + var,var" << endl;
    Union* u = new Union(left,right);
    u->set_dynamic(true);
    return *u;
}


Union& operator+(const AbstractObject& left, AbstractObject& right)
{
   // cout << "//Operator + const, var " << endl;
    Union* u = new Union(right,left);
    u->set_dynamic(true);
    return *u;
}


Union& operator+(AbstractObject& left, const AbstractObject& right)
{
    //cout << "//Operator + var, const" << endl;

    //AbstractObject& right_clone = right.clone();
    Union* u = new Union(left,right);
    u->set_dynamic(true);

    return *u;
}


Union& operator+(const AbstractObject& left, const AbstractObject& right)
{
    //cout << "//Operator + const,const " << endl;
   // AbstractObject& left_clone = left.clone();
   // AbstractObject& right_clone = right.clone();

   // Union* u = new Union(left_clone.link(),right_clone.link());
    Union* u = new Union(left,right);
    u->set_dynamic(true);

    return *u;
}

void Union::print_ast(int indent) const
{
     cout << "//";

    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << "Union [refs:" << refs() << ", "
         << (is_dynamic() ? "Dynamic" : "Static") << ", "
         << (copied_by_ref() ? "Ref." : "Copy")
         << "]" << endl;

    if (left)
        left->print_ast(indent+2);

    if (right)
        right->print_ast(indent+2);

}



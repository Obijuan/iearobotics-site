/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Juan Gonzalez-Gomez
 * @author[creator] Alberto Valero-Gomez
 * @author[creator] Mario Almagro
 *
 * OOML is licensed under the Common Creative License,
 * Attribution-ShareAlike 3.0
 *
 * You are free:
 *   - to Share - to copy, distribute and transmit the work
 *   - to Remix - to adapt the work
 *
 * Under the following conditions:
 *   - Attribution. You must attribute the work in the manner specified
 *     by the author or licenser (but not in any way that suggests that
 *     they endorse you or your use of the work).
 *   - Share Alike. If you alter, transform, or build upon this work,
 *     you may distribute the resulting work only under the same or
 *     similar license to this one.
 *
 * Any of the above conditions can be waived if you get permission
 * from the copyright holder.  Nothing in this license impairs or
 * restricts the author's moral rights.
 *
 * It is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE.
 **********************************************************************/

#include <iostream>
#include <fstream>
#include "Extrudeddxf.h"

using namespace std;

ExtrudedDXF& ExtrudedDXF::clone() const
{
    ExtrudedDXF* object = new ExtrudedDXF(file, height, convexity);
    object->set_dynamic(true);

    return *object;
}

string ExtrudedDXF::gen_scad(int indent) const
{
    stringstream scad_code;
    scad_code << spaces(indent);
    scad_code << "linear_extrude(file =\"" << file << "\",";
    scad_code << "height = "
              << height
              << ", center = true, convexity = "
              << convexity
              << ");";
    scad_code << endl;

    return scad_code.str();
}

void ExtrudedDXF::extrude_from_file(string file_name)
{
    ifstream dxf_file;
    dxf_file.open(file_name.c_str());
    if (dxf_file) {
        file = file_name;
        dxf_file.close();
    }
    else {
        cerr << "Cannot Open " << file_name << " File!" << endl;
    }
}

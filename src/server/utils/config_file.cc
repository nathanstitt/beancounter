/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */


#include "bc-server/utils/config_file.h"
#include "bc-server/utils/xml/init.h"
#include "bc-server/utils/xml/node.h"
#include <iostream>

using namespace utils;

static config_file* pinstance = 0;


config_file::config_file() {
	if ( ! this->init( "/etc/beancounter.xml" ) ){
		std::cerr << "FAILED TO LOAD CONFIG FILE /etc/beancounter.xml" << std::endl;
	}
}

config_file::~config_file() {
	
// 	utils::xml::node &root = this->get_root_node();
// 	std::cout << root;

}

config_file*
config_file::instance(){
        return pinstance;
}


bool
config_file::initialize(){
	if (pinstance == 0){  // is it the first call?
		pinstance = new config_file; // create sole instance
		callback cb;
		utils::register_callback( cb );
		return true;
        } else {
		return false;
	}
}

bool
config_file::callback::shutdown() {
	delete pinstance;
	pinstance = 0;
	return true;
};

config_file::callback*
config_file::callback::clone() const {
	return new callback;
}

std::string
config_file::callback::name() const {
	return "config_file";
}

/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * commas.cc - Wed Jan 23 03:11:13 2002
 * Copyright (C) 2001 Nathan Stitt  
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


#include <string>
#include "bc-server/sql/commas.h"

using namespace SQL;

commas::commas(){
	times_called_=0;
}

char
commas::get(){
	if ( times_called_++ )
		return ',';
	else 
		return ' ';

}

int
commas::times_called() const {
	std::cout << times_called_ << " times\n";
	return times_called_;
}

void
commas::reset(){
	times_called_=0;
}

std::ostream &
::operator << ( std::ostream& out_stream, SQL::commas &comma ){
	out_stream << comma.get();
        return out_stream;
}

#!/usr/bin/perl -w

use strict;

my @fields = <STDIN>;

die "usage: psql -hpostgres omniturtle  -c '\\d <table>' | gen_table_header.pl" if (! @fields );

my ($table) = $fields[0] =~ m/Table\s+\"(\w+)/;

my $i=0;

print <<EOT;
/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * \$Id$ 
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

#ifndef _SQL_TABLES_H_
#define _SQL_TABLES_H_

#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/sql/notifying_field.h"
#include "bc-server/sql/valued_field.h"
#include "bc-server/utils/conversion_functors.h"

namespace SQL {
        namespace TABLES {
                struct $table : public table {
		    $table() : table("$table") { }
EOT

my $num_fields = @fields;
for ( my $line = 3; $line < $num_fields - 3; $line++ ) {
    my  @matches = $fields[$line] =~ m/^\s+(\w+)\s+\|\s+(\w+)/;
    print_table($table,@matches);
    my ( $seq ) = $fields[$line] =~ m/default nextval\(\'(\w+)\'/;
    if ( $seq ){
	print_table($table,$seq,$matches[1]);
    }
}
print "                };\n\n";
print "        } // namspace TABLES \n\n";
print "} // namespace SQL \n\n";
print "#endif // _SQL_TABLES_H_\n";




sub print_table {
    my ($table,$field,$type) = @_;
    my $conv = "";
    if ( $type eq "integer" ) {
	$conv = "int_t";
    } elsif ( $type eq "text" ) {
	$conv = "str_t";
    } else {
	die "don't know how to handle table $table, field $field's type of $type\n";
    }
    print <<EOT;
                        // $field
                        struct $field\_v : public valued_field<UTILS::$conv> {
                                $field\_v( const $field\_v& ptr) : valued_field<UTILS::$conv>( ptr )  { }
                                $field\_v() : valued_field<UTILS::$conv>( "$field","$table" ) { }
                                virtual $field\_v* clone() const { return new $field\_v( *this );  }
                                virtual $field\_v* create() const { return new $field\_v(); }

                        };
                        template<class T>
                        struct $field\_n : public notifying_field<T,UTILS::$conv> {
                                $field\_n( const $field\_n& ptr) : notifying_field<T,UTILS::$conv>( ptr )  { }
                                $field\_n( T *notify = 0 ) : notifying_field<T,UTILS::$conv>( "$field","$table",notify ) { }
                                virtual $field\_n* clone() const { return new $field\_n<T>( *this ); }
                                virtual $field\_n* create() const {
                                        return new $field\_n<T>();
                                }
                        };
EOT


}



#!/usr/bin/perl -w

use strict;

my @fields = <STDIN>;

die "usage: psql -hpostgres omniturtle  -c '\\d <table>' | gen_table_header.pl"
if (! @fields >2 );

my ($table) = $fields[0] =~ m/Table\s+\"(\w+)/;
my $u_table = uc($table);
my $i=0;

print <<EOT;
/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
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

#ifndef _SQL_TABLES_$u_table\_H_
#define _SQL_TABLES_$u_table\_H_

#include "bc-server/sql/rdms.h"
#include "bc-server/sql/table.h"
#include "bc-server/sql/field.h"
#include "bc-server/utils/conversion_functors.h"

namespace sql {
        namespace tables {
                //! table $table
                struct $table : public table {
		    $table() : table("$table") { }
EOT

my $num_fields = @fields;
for ( my $line = 3; $line < $num_fields; $line++ ) {
    next if ( $fields[$line] !~ m/.*\|.*\|/ );
    my  @matches = $fields[$line] =~ m/^\s+(\w+)\s+\|\s+(\w+)/;
    print_table($table,@matches);
    my ( $seq ) = $fields[$line] =~ m/default nextval\(\'(\w+)\'/;
    if ( $seq ){
	print_table($table,$seq,$matches[1]);
    }
}
print "                };\n\n";
print "        } // namspace tables \n\n";
print "} // namespace sql \n\n";
print "#endif //  _SQL_TABLES_$u_table\_H_\n";




sub print_table {
    my ($table,$field,$type) = @_;
    my $conv = "";
    if ( $type eq "integer" ) {
	$conv = "int_t";
    } elsif ( $type eq "text" ) {
	$conv = "str_t";
    } elsif ( $type eq "timestamp" ) {
	$conv = "int_t";
    } elsif ( $type eq "boolean" ) {
	$conv = "bool_t";
    } else {
	die "don't know how to handle table $table, field $field\'s type of $type\n";
    }
    print <<EOT;

                        //! field $field
                        template< typename T = null_observer<utils::$conv> >
                        struct $field : public field<utils::$conv,T> {
                                //! ctor
                                $field() : field<utils::$conv, T >( "$field","$table" ) {
EOT
print "                                        this->set_select_as( ::sql::rdms::epoch_date(\"$field\") );\n" if ( $type eq "timestamp" );
print <<EOT;
                                }
                                //! copy ctor
                                $field( const $field& ptr) : field<utils::$conv,T >( ptr )  { }
                                //! clone field instance
                                virtual $field<T>* clone() const { return new $field<T>( *this );  }
                                //! create new instance
                                virtual $field<T>* create() const { return new $field<T>(); }

                        };

EOT


}



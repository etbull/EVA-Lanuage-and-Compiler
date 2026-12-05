#pragma once

/*

Context Free Grammer

P -> S P | epsilon
S -> I = E; | if ( E ) { P } else { p }
            | if ( E ) { P } 
            | while ( E ) { P } 
            | E;
E -> C (('+' | '-') C)*
C -> T (('*' | '/') T)*
T -> I | N | '(' E ')'

*/


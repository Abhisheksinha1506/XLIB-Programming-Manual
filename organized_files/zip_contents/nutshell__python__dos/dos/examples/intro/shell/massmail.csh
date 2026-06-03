#!/bin/csh
foreach x (*.py)
    echo $x
    mail stuff@psa.org -s $x < $x
end

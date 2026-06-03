sqlplus $1 @XVINST UNIX $2
convert30 -d XVLIB.inp XVLIB $1
convert30 -i XVLIB.inp XVLIB $1
generate30 -t XVWRKBCH $1
generate30 -t XVANLYZE $1
generate30 -t XVOPTBRK $1
generate30 -t XVSETBRK $1
generate30 -t XVREVBRK $1
generate30 -t XVMNTBRK $1
generate30 -t XVFRMEDT $1
generate30 -t XVLOV $1
generate30 -t XVMSGBOX $1
generate30 -t XVINFO $1

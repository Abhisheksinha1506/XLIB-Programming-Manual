MKDIR %3
COPY %1:\*.* %3
COPY %1:\XVANLYZE.DOS %3\XVANLYZE.INP
%2:
CD %3
convert -d xvlib.inp xvlib %4/%5
convert -i xvlib.inp xvlib %4/%5
SQLPLUS %4/%5 @XVINST DOS %3\
generate -t xvwrkbch %4/%5
generate -t xvanlyze %4/%5
generate -t xvlov %4/%5
generate -t xvmsgbox %4/%5
generate -t xvinfo %4/%5
generate -t xvsetbrk %4/%5
generate -t xvmntbrk %4/%5
generate -t xvoptbrk %4/%5
generate -t xvrevbrk %4/%5
generate -t xvfrmedt %4/%5

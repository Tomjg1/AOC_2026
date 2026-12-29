#! /bin/awk -f
FNR == 1{len=length($0)} {if(length($0) > len) len = length($o)} ENDFILE {print len}

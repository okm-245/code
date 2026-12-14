#1�set ip gw dns
sleep 1
ifconfig eth0 192.168.44.160 netmask 255.255.254.0
route add default gw 192.168.45.254 dev eth0
echo "nameserver 114.114.114.114" > /etc/resolv.conf


#2.set telnetd
sleep 1
telnetd

#3.set connect nfs server command
sleep 1
mount -o nolock 192.168.44.161:/home/okm/nfs_shared /tmp/

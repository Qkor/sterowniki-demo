make -C driver_with_mutex
make -C driver_without_mutex
make -C test

echo "----------"

cd driver_with_mutex
sudo insmod demo.ko 
../test/test
echo "Driver with mutex: "
cat /dev/demo_mutex
sudo rmmod demo.ko 

cd ../driver_without_mutex
sudo insmod demo.ko 
../test/test
echo "Driver without mutex: "
cat /dev/demo_mutex
sudo rmmod demo.ko 

echo "----------"

## Build shell
```
~/hq/projects/fishin && docker run -it --rm -v "$PWD":/root/workspace -w /root/workspace aemiii91/miyoomini-toolchain:latest
```

## Compiling
```
$CROSS_COMPILE` = `/opt/miyoomini-toolchain/usr/bin/arm-linux-gnueabihf-
```

```
make dist
scp -r dist/Fishin onion@192.168.128.146:/mnt/SDCARD/App/
```

## SSH
```
ssh onion@192.168.128.146
```
password: onion

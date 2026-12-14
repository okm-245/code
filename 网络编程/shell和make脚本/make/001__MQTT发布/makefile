SRC=./Sourse/main.c ./Sourse/my_mqtt.c
TARGET=./Executable/main
INCLUDE_PATH=-I./Include/
LIBRARY_PATH=-L./Library/ -lmosquitto

#编译命令全部变量来替换
$(TARGET):$(SRC)
	gcc $(SRC) -o $(TARGET) $(INCLUDE_PATH) $(LIBRARY_PATH)

clean:
	rm $(TARGET)

send:
	@echo $(SRC)
	@echo $(TARGET)
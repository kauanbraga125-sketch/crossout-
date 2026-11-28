#include "../source/native_catalog.h"
#include <orbis/libkernel.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <vector>
#include <string>

// This exercises the actual native adapter, replacing only the kernel calls.
// Never invokes a PS4 syscall on the host.
static int mode=0,calls=0,closed=0,failures=0,passes=0;
static int32_t kernel_error(int err){return (int32_t)(0x80020000u|(uint32_t)err);}
extern "C" int32_t sceKernelOpen(const char*,int32_t,uint16_t){
 calls=0;
 if(mode==1)return kernel_error(EACCES);
 if(mode==2)return kernel_error(ENOENT);
 if(mode==3)return kernel_error(ENOSYS);
 return 10;
}
extern "C" int32_t sceKernelGetdents(int32_t,char* out,int){
 ++calls;
 if(mode==4&&calls==1)return kernel_error(EINTR);
 if(mode==5)return kernel_error(EACCES);
 if(mode==6){memset(out,0,8);return 8;}
 if(mode==7&&calls==2)return kernel_error(EACCES);
 if(calls>(mode==4?2:1))return 0;
 memset(out,0,24);
 uint16_t rec=24;
 memcpy(out+4,&rec,2);
 out[7]=9;
 memcpy(out+8,"CUSA12345",10);
 return 24;
}
extern "C" int32_t sceKernelClose(int32_t){
 ++closed;
 return mode==8?kernel_error(EIO):0;
}
static void check(bool ok,const char* name){
 printf("%s native-catalog: %s\n",ok?"PASS":"FAIL",name);
 if(ok)passes++;else failures++;
}
int main(){
 std::vector<std::string> names;
 check(usbfix_native_list_directory("/fixture",names)==0&&names.size()==1&&names[0]=="CUSA12345","native records parsed");
 mode=1;
 check(usbfix_native_list_directory("/fixture",names)==-EACCES&&names.empty(),"native open permission preserved");
 mode=2;
 check(usbfix_native_list_directory("/fixture",names)==-ENOENT&&names.empty(),"native missing distinct from empty");
 mode=4;
 check(usbfix_native_list_directory("/fixture",names)==0&&calls==3&&names.size()==1,"interrupted read retried");
 mode=5;
 check(usbfix_native_list_directory("/fixture",names)==-EACCES&&names.empty(),"read permission preserved");
 mode=7;
 check(usbfix_native_list_directory("/fixture",names)==-EACCES&&names.empty(),"partial read never reports partial list");
 char tmp[]="/tmp/usb-native-test-XXXXXX";
 const char* path=mkdtemp(tmp);
 if(!path)return 2;
 const std::string file=std::string(path)+"/CUSA99999";
 FILE* fp=fopen(file.c_str(),"wb");
 if(!fp)return 2;
 fclose(fp);
 mode=3;
 check(usbfix_native_list_directory(path,names)==0&&names.size()==1&&names[0]=="CUSA99999","ENOSYS fallback uses real host POSIX directory");
 mode=6;
 check(usbfix_native_list_directory(path,names)==0&&names.size()==1&&names[0]=="CUSA99999","invalid record fallback does not leak native partial entries");
 mode=1;
 check(usbfix_native_list_directory(path,names)==-EACCES&&names.empty(),"permission failure never uses fallback even when POSIX readable");
 mode=8;
 check(usbfix_native_list_directory("/no-such-usbfix-dir",names)!=0&&names.empty(),"close failure cannot become a successful empty list");
 check(usbfix_native_list_directory("relative",names)==-EINVAL&&names.empty(),"relative path blocked");
 unlink(file.c_str());rmdir(path);
 printf("NATIVE CATALOG RESULT: %d passes, %d failures\n",passes,failures);
 return failures?1:0;
}

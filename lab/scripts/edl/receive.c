#include <libusb.h>
#include <stdio.h>
#include <stdint.h>
#include <endian.h>
int main(void) {
 libusb_context *ctx=NULL; libusb_device_handle *handle=NULL;
 libusb_device **list=NULL; struct libusb_config_descriptor *cfg=NULL;
 if(libusb_init(&ctx))return 1;
 ssize_t cnt=libusb_get_device_list(ctx,&list);
 int result=2;
 for (ssize_t i=0;i<cnt;i++){
   struct libusb_device_descriptor desc;
   libusb_device *dev=list[i]; uint8_t ports[8];
   if(libusb_get_device_descriptor(dev,&desc)!=0 || desc.idVendor!=0x05c6 || desc.idProduct!=0x9008 ||
      libusb_get_bus_number(dev)!=1 || libusb_get_port_numbers(dev,ports,8)!=1 || ports[0]!=3)continue;
   if(libusb_get_active_config_descriptor(dev,&cfg)!=0 || cfg->bNumInterfaces!=1 || cfg->interface[0].num_altsetting!=1)break;
   const struct libusb_interface_descriptor *iface=cfg->interface[0].altsetting;
   printf("05c6:9008 bcdUSB=%04x interface=%u class=%02x/%02x/%02x\n",desc.bcdUSB,iface->bInterfaceNumber,iface->bInterfaceClass,iface->bInterfaceSubClass,iface->bInterfaceProtocol);
   int in=0, num=iface->bInterfaceNumber;
   for(int j=0;j<iface->bNumEndpoints;j++){
     const struct libusb_endpoint_descriptor *ep=iface->endpoint+j;
     if((ep->bmAttributes & LIBUSB_TRANSFER_TYPE_MASK)!=LIBUSB_TRANSFER_TYPE_BULK)continue;
     printf("bulk ep=%02x maxpacket=%u\n",ep->bEndpointAddress,ep->wMaxPacketSize);
     if((ep->bEndpointAddress & LIBUSB_ENDPOINT_IN)!=0)in=ep->bEndpointAddress;
   }
   if(!in)break;
   int rc=libusb_open(dev,&handle);
   if(rc){printf("open %s\n",libusb_error_name(rc));break;}
   printf("kernel_bound=%d\n",libusb_kernel_driver_active(handle,num));
   rc=libusb_set_auto_detach_kernel_driver(handle,1);
   if(!rc)rc=libusb_claim_interface(handle,num);
   if(rc){printf("claim %s\n",libusb_error_name(rc));break;}
   uint32_t data[1024]={0}; int got=0;
   rc=libusb_bulk_transfer(handle,in,(unsigned char *)data,sizeof(data),&got,4500);
   printf("IN %s bytes=%d\n",libusb_error_name(rc),got);
   if(!rc && got==48 && le32toh(data[0])==1 && le32toh(data[1])==48){
     printf("HELLO version=%u compatible=%u max_length=%u mode=%u\n",le32toh(data[2]),le32toh(data[3]),le32toh(data[4]),le32toh(data[5]));
     result=0;
   }else result=3;
   printf("release %s\n",libusb_error_name(libusb_release_interface(handle,num)));break;
 }
 if(handle)libusb_close(handle);
 if(cfg)libusb_free_config_descriptor(cfg);
 if(cnt>=0)libusb_free_device_list(list,1);
 libusb_exit(ctx);return result;
}

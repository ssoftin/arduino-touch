  static const uint8_t reportDescriptor[] PROGMEM = { // touch
        0x05, 0x0d,                    // USAGE_PAGE (Digitizer)
        0x09, 0x02,                    // USAGE (Pen)
        0xa1, 0x01,                    // COLLECTION (Application)
		
		// declare a finger collection
        0x09, 0x20,                    //   Usage (Stylus)
        0xA1, 0x00,                    //   Collection (Physical)

        // Declare a finger touch (finger up/down)
        0x09, 0x42,                    //     Usage (Tip Switch)
		0x09, 0x32,                    //     USAGE (In Range)
        0x15, 0x00,                    //     LOGICAL_MINIMUM (0)
        0x25, 0x01,                    //     LOGICAL_MAXIMUM (1)
        0x75, 0x01,                    //     REPORT_SIZE (1)
        0x95, 0x02,                    //     REPORT_COUNT (2)
        0x81, 0x02,                    //     INPUT (Data,Var,Abs)

        // Declare the remaining 6 bits of the first data byte as constant -> the driver will ignore them
        0x75, 0x01,                    //     REPORT_SIZE (1)
        0x95, 0x06,                    //     REPORT_COUNT (6)
        0x81, 0x01,                    //     INPUT (Cnst,Ary,Abs)

        // Define absolute X and Y coordinates of 16 bit each (percent values multiplied with 100)
        // http://www.usb.org/developers/hidpage/Hut1_12v2.pdf
        // Chapter 16.2 says: "In the Stylus collection a Pointer physical collection will contain the axes reported by the stylus."
        0x05, 0x01,                    //     Usage Page (Generic Desktop)
        0x09, 0x01,                    //     Usage (Pointer)
        0xA1, 0x00,                    //     Collection (Physical)
        0x09, 0x30,                    //        Usage (X)
        0x09, 0x31,                    //        Usage (Y)
        0x16, 0x00, 0x00,              //        Logical Minimum (0)
        0x26, 0x10, 0x27,              //        Logical Maximum (10000)
        0x36, 0x00, 0x00,              //        Physical Minimum (0)
        0x46, 0x10, 0x27,              //        Physical Maximum (10000)
        0x66, 0x00, 0x00,              //        UNIT (None)
        0x75, 0x10,                    //        Report Size (16),
        0x95, 0x02,                    //        Report Count (2),
        0x81, 0x02,                    //        Input (Data,Var,Abs)
        0xc0,                          //     END_COLLECTION

        0xc0,                          //   END_COLLECTION
        0xc0                           // END_COLLECTION

        // With this declaration a data packet must be sent as:
        // byte 1   -> "touch" state          (bit 0 = pen up/down, bit 1 = In Range)
        // byte 2,3 -> absolute X coordinate  (0...10000)
        // byte 4,5 -> absolute Y coordinate  (0...10000)
  };
       

class TouchScreen : public PluggableUSBModule {

  uint8_t epType[1];
  uint8_t protocol;
  uint8_t idle;

  typedef struct ATTRIBUTE_PACKED {
    uint8_t buttons;
    int16_t xAxis;
    int16_t yAxis;
  } ReportData;

public:

  TouchScreen() : PluggableUSBModule(1, 1, epType), protocol(HID_REPORT_PROTOCOL), idle(1) {
    epType[0] = EP_TYPE_INTERRUPT_IN;
    PluggableUSB().plug(this);
  }


  int getInterface(uint8_t* interfaceCount) override {
    *interfaceCount += 1;

    HIDDescriptor interface = {
      D_INTERFACE(pluggedInterface, 
                  1, 
                  USB_DEVICE_CLASS_HUMAN_INTERFACE, 
                  HID_SUBCLASS_NONE, 
                  HID_PROTOCOL_NONE),
      D_HIDREPORT(sizeof(reportDescriptor)),
      D_ENDPOINT(USB_ENDPOINT_IN(pluggedEndpoint),
                  USB_ENDPOINT_TYPE_INTERRUPT, 
                  USB_EP_SIZE, 
                  0x01)
    };

    return USB_SendControl(0, &interface, sizeof(interface));
  }


  int getDescriptor(USBSetup& setup) override {
    if (setup.wIndex != pluggedInterface) return 0;
    if (setup.bmRequestType != REQUEST_DEVICETOHOST_STANDARD_INTERFACE) return 0;

    if (setup.wValueH == HID_HID_DESCRIPTOR_TYPE) {
      HIDDescDescriptor desc = D_HIDREPORT(sizeof(reportDescriptor));
      return USB_SendControl(0, &desc, sizeof(desc));
    }
    
    if (setup.wValueH == HID_REPORT_DESCRIPTOR_TYPE) {
      protocol = HID_REPORT_PROTOCOL;
      return USB_SendControl(TRANSFER_PGM, reportDescriptor, sizeof(reportDescriptor));
    }

    return 0;
  }


  bool setup(USBSetup& setup) override {
    if (pluggedInterface != setup.wIndex) {
      return false;
    }

    if (setup.bmRequestType == REQUEST_DEVICETOHOST_CLASS_INTERFACE) {
      if (setup.bRequest == HID_GET_REPORT) {
        // TODO: HID_GetReport();
        return true;
      }
      if (setup.bRequest == HID_GET_PROTOCOL) {
        // TODO: Send8(protocol);
        return true;
      }
    }

    if (setup.bmRequestType == REQUEST_HOSTTODEVICE_CLASS_INTERFACE) {
      if (setup.bRequest == HID_SET_PROTOCOL) {
        protocol = setup.wValueL;
        return true;
      }
      if (setup.bRequest == HID_SET_IDLE) {
        idle = setup.wValueH;
        return true;
      }
    }

    return false;
  }

  void SendReport(void* data, int length) {
    USB_Send(pluggedEndpoint | TRANSFER_RELEASE, data, length);
  }

  void touch(int b, int x, int y) {
    ReportData data;

    data.buttons = b;
    data.xAxis = x;
    data.yAxis = y;
    SendReport(&data, sizeof(data));
  }
};


TouchScreen touchScreen;
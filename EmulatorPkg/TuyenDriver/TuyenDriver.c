#include <Uefi.h>
#include <Library/UefiDriverEntryPoint.h>   // Thư viện cho điểm đầu vào của Driver
#include <Library/UefiBootServicesTableLib.h> // Thư viện để sử dụng bảng gBS (Boot Services)
#include <Library/UefiLib.h>               // Thư viện tiện ích (hàm Print...)
#include <Library/DebugLib.h>              // Thư viện để in log debug ra console

// --- ĐỊNH NGHĨA PROTOCOL ---
// Protocol thực chất là một Struct chứa các con trỏ hàm.
// Driver và App phải dùng chung cấu trúc này.
typedef struct _TUYEN_PROTOCOL {
  void (*Hello)(void);
} TUYEN_PROTOCOL;

// --- ĐỊNH NGHĨA GUID ---
// Mỗi Protocol cần một mã định danh duy nhất (128-bit).
// Nếu App dùng GUID khác Driver, nó sẽ không bao giờ tìm thấy nhau.
EFI_GUID gTuyenProtocolGuid = { 
  0x12345678, 0x1234, 0x1234, { 0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf0 } 
};

// --- HÀM THỰC THI (IMPLEMENTATION) ---
// Đây là hàm thực sự nằm trong Driver sẽ được App gọi.
void TuyenHello(void) {
  Print(L"TuyenDriver phan hoi: Hello tuyen tai nang!\n");
}

// Khởi tạo Struct Protocol với con trỏ trỏ tới hàm TuyenHello
TUYEN_PROTOCOL mTuyenProtocol = { TuyenHello };

// --- ENTRY POINT DRIVER ---
EFI_STATUS 
EFIAPI 
TuyenDriverEntry (
  IN EFI_HANDLE        ImageHandle,  // Handle của file Driver khi load vào RAM
  IN EFI_SYSTEM_TABLE  *SystemTable  // Con trỏ tới bảng hệ thống UEFI
  ) 
{
  EFI_STATUS Status;

  // InstallProtocolInterface: Đăng ký bộ hàm (Protocol) này vào hệ thống
  // Sau khi lệnh này chạy xong, App mới có thể dùng LocateProtocol để tìm.
  Status = gBS->InstallProtocolInterface (
                  &ImageHandle,           // Gán Protocol vào Handle của chính Driver
                  &gTuyenProtocolGuid,    // Dùng mã GUID để định danh
                  EFI_NATIVE_INTERFACE,   // Kiểu giao diện mặc định
                  &mTuyenProtocol         // Địa chỉ của Struct chứa các hàm
                  );

  if (!EFI_ERROR(Status)) {
    Print(L"TuyenDriver: Da dang ky Protocol:TuyenHello thanh cong vao he thong!\n");
  }

  return Status;
}

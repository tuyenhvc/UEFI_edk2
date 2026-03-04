#include <Uefi.h>
#include <Library/UefiApplicationEntryPoint.h> // Thư viện cho điểm đầu vào của App
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

// Định nghĩa lại cấu trúc giống hệt Driver để trình biên dịch hiểu cách gọi hàm
typedef struct _TUYEN_PROTOCOL {
  void (*Hello)(void);
} TUYEN_PROTOCOL;

// Dùng chung GUID với Driver
EFI_GUID gTuyenProtocolGuid = { 
  0x12345678, 0x1234, 0x1234, { 0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde, 0xf0 } 
};

// --- ENTRY POINT APP ---
EFI_STATUS 
EFIAPI 
UefiMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  ) 
{
  TUYEN_PROTOCOL *TuyenInterface = NULL;
  EFI_STATUS Status;

  // LocateProtocol: Tìm kiếm Protocol trong "danh bạ" của hệ thống dựa trên GUID
  Status = gBS->LocateProtocol (
                  &gTuyenProtocolGuid, // Tìm GUID này
                  NULL,                // Không cần quan tâm Driver nào cung cấp (chọn cái đầu tiên)
                  (VOID **)&TuyenInterface // Nếu thấy, gán địa chỉ vào biến TuyenInterface
                  );

  if (EFI_ERROR(Status)) {
    // Nếu Driver chưa được 'load', Status sẽ báo lỗi
    Print(L"TuyenApp: Khong tim thay Driver. Chay 'load TuyenDriver.efi' de load\n");
  } else {
    // Nếu tìm thấy, ta gọi hàm thông qua con trỏ interface
    // Lúc này luồng xử lý sẽ nhảy sang code của Driver
    TuyenInterface->Hello();
  }

  return EFI_SUCCESS;
}

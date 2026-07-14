export function formatCurrency(value: string | number): string {
  const num = typeof value === "string" ? Number(value.replace(/\D/g, "")) : value;
  if (!num || Number.isNaN(num)) return "";
  return new Intl.NumberFormat("vi-VN").format(num);
}

export function parseAmount(value: string): string {
  return value.replace(/\D/g, "");
}

export function removeVietnameseTones(str: string): string {
  return str
    .normalize("NFD")
    .replace(/[\u0300-\u036f]/g, "")
    .replace(/đ/g, "d")
    .replace(/Đ/g, "D");
}

export function buildQrUrl(
  bankBin: string,
  accountNumber: string,
  options: {
    amount?: string;
    content?: string;
    accountName?: string;
  } = {},
): string {
  const base = `https://img.vietqr.io/image/${bankBin}-${accountNumber}-compact2.png`;
  const params = new URLSearchParams();

  if (options.amount) params.set("amount", options.amount);
  if (options.content) params.set("addInfo", removeVietnameseTones(options.content));
  if (options.accountName) params.set("accountName", removeVietnameseTones(options.accountName));

  const query = params.toString();
  return query ? `${base}?${query}` : base;
}

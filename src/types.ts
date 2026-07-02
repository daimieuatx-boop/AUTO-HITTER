export interface Bank {
  id: number;
  name: string;
  code: string;
  bin: string;
  shortName: string;
  logo: string;
  transferSupported: number;
  lookupSupported: number;
}

export interface TransferFormData {
  bankBin: string;
  accountNumber: string;
  accountName: string;
  amount: string;
  content: string;
}

export const QUICK_AMOUNTS = [
  { label: "50k", value: 50000 },
  { label: "100k", value: 100000 },
  { label: "200k", value: 200000 },
  { label: "500k", value: 500000 },
  { label: "1tr", value: 1000000 },
] as const;

export const MAX_CONTENT_LENGTH = 50;

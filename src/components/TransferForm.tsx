import { BankSelect } from "./BankSelect";
import type { Bank } from "../types";
import { MAX_CONTENT_LENGTH, QUICK_AMOUNTS } from "../types";
import { formatCurrency, parseAmount } from "../utils/format";

interface TransferFormProps {
  banks: Bank[];
  banksLoading: boolean;
  bankBin: string;
  accountNumber: string;
  accountName: string;
  amount: string;
  content: string;
  onBankChange: (bin: string) => void;
  onAccountNumberChange: (v: string) => void;
  onAccountNameChange: (v: string) => void;
  onAmountChange: (v: string) => void;
  onContentChange: (v: string) => void;
}

export function TransferForm({
  banks,
  banksLoading,
  bankBin,
  accountNumber,
  accountName,
  amount,
  content,
  onBankChange,
  onAccountNumberChange,
  onAccountNameChange,
  onAmountChange,
  onContentChange,
}: TransferFormProps) {
  return (
    <section className="panel form-panel">
      <div className="panel-header">
        <div className="panel-icon form-icon">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2">
            <rect x="2" y="5" width="20" height="14" rx="2" />
            <path d="M2 10h20" />
          </svg>
        </div>
        <div>
          <h2>Thông tin chuyển khoản</h2>
          <p>Nhập thông tin tài khoản nhận tiền</p>
        </div>
      </div>

      <div className="panel-body">
        <BankSelect
          banks={banks}
          value={bankBin}
          onChange={onBankChange}
          loading={banksLoading}
        />

        <div className="field">
          <label htmlFor="account-number">Số tài khoản</label>
          <input
            id="account-number"
            type="text"
            inputMode="numeric"
            placeholder="Nhập số tài khoản"
            value={accountNumber}
            onChange={(e) => onAccountNumberChange(e.target.value.replace(/\s/g, ""))}
            autoComplete="off"
          />
        </div>

        <div className="field">
          <label htmlFor="account-name">
            Tên người nhận <span className="optional">(tùy chọn)</span>
          </label>
          <input
            id="account-name"
            type="text"
            placeholder="NGUYEN VAN A"
            value={accountName}
            onChange={(e) => onAccountNameChange(e.target.value.toUpperCase())}
            autoComplete="off"
          />
        </div>

        <div className="field">
          <label htmlFor="amount">
            Số tiền <span className="optional">(tùy chọn)</span>
          </label>
          <div className="amount-input-wrap">
            <input
              id="amount"
              type="text"
              inputMode="numeric"
              placeholder="0"
              value={amount ? formatCurrency(amount) : ""}
              onChange={(e) => onAmountChange(parseAmount(e.target.value))}
            />
            <span className="currency">₫</span>
          </div>
          <div className="quick-amounts">
            {QUICK_AMOUNTS.map((item) => (
              <button
                key={item.value}
                type="button"
                className={`chip ${amount === String(item.value) ? "active" : ""}`}
                onClick={() => onAmountChange(String(item.value))}
              >
                {item.label}
              </button>
            ))}
          </div>
        </div>

        <div className="field">
          <label htmlFor="content">
            Nội dung chuyển khoản <span className="optional">(tùy chọn)</span>
          </label>
          <textarea
            id="content"
            rows={3}
            placeholder="Nội dung thanh toán..."
            maxLength={MAX_CONTENT_LENGTH}
            value={content}
            onChange={(e) => onContentChange(e.target.value)}
          />
          <span className="char-count">
            {content.length}/{MAX_CONTENT_LENGTH}
          </span>
        </div>
      </div>
    </section>
  );
}

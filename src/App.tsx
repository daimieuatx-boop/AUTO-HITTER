import { useMemo, useState } from "react";
import { Header } from "./components/Header";
import { TransferForm } from "./components/TransferForm";
import { QRPreview } from "./components/QRPreview";
import { useBanks } from "./hooks/useBanks";
import { buildQrUrl } from "./utils/format";

export default function App() {
  const { banks, loading } = useBanks();
  const [bankBin, setBankBin] = useState("");
  const [accountNumber, setAccountNumber] = useState("");
  const [accountName, setAccountName] = useState("");
  const [amount, setAmount] = useState("");
  const [content, setContent] = useState("");

  const selectedBank = banks.find((b) => b.bin === bankBin);
  const isReady = Boolean(bankBin && accountNumber.trim());

  const qrUrl = useMemo(() => {
    if (!isReady) return null;
    return buildQrUrl(bankBin, accountNumber.trim(), {
      amount: amount || undefined,
      content: content || undefined,
      accountName: accountName || undefined,
    });
  }, [bankBin, accountNumber, amount, content, accountName, isReady]);

  return (
    <div className="app">
      <div className="bg-glow bg-glow-1" />
      <div className="bg-glow bg-glow-2" />
      <div className="bg-grid" />

      <div className="container">
        <Header />

        <main className="main-grid">
          <TransferForm
            banks={banks}
            banksLoading={loading}
            bankBin={bankBin}
            accountNumber={accountNumber}
            accountName={accountName}
            amount={amount}
            content={content}
            onBankChange={setBankBin}
            onAccountNumberChange={setAccountNumber}
            onAccountNameChange={setAccountName}
            onAmountChange={setAmount}
            onContentChange={setContent}
          />

          <QRPreview
            bank={selectedBank}
            accountNumber={accountNumber}
            accountName={accountName}
            amount={amount}
            content={content}
            qrUrl={qrUrl}
            isReady={isReady}
          />
        </main>

        <footer className="footer">
          <p>
            Mã QR tuân thủ chuẩn <strong>VietQR</strong> — quét bằng app ngân hàng hoặc ví điện tử
          </p>
        </footer>
      </div>
    </div>
  );
}

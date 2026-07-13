import { PageHeader } from "../components/PageHeader";
import { guides } from "../data/sample";

export function GuidesPage() {
  return (
    <div className="inner-page">
      <PageHeader
        title="Hướng dẫn"
        description="Tài liệu hướng dẫn nhập vai, cách chơi và các quy trình trên server."
      />
      <ul className="content-list">
        {guides.map((guide) => (
          <li key={guide.id} className="content-row">
            <div className="row-meta">
              <span className="tag">{guide.level}</span>
            </div>
            <h2>{guide.title}</h2>
            <ol className="step-list">
              {guide.steps.map((step) => (
                <li key={step}>{step}</li>
              ))}
            </ol>
          </li>
        ))}
      </ul>
    </div>
  );
}

import { PageHeader } from "../components/PageHeader";
import { rules } from "../data/sample";

export function RulesPage() {
  return (
    <div className="inner-page">
      <PageHeader
        title="Nội quy"
        description="Nội quy roleplay và quy định chung khi tham gia server Nova City."
      />
      <ul className="content-list">
        {rules.map((section) => (
          <li key={section.id} className="content-row">
            <h2>{section.group}</h2>
            <ul className="rule-items">
              {section.items.map((item) => (
                <li key={item}>{item}</li>
              ))}
            </ul>
          </li>
        ))}
      </ul>
    </div>
  );
}

import { Link } from "react-router-dom";

interface PageHeaderProps {
  title: string;
  description: string;
}

export function PageHeader({ title, description }: PageHeaderProps) {
  return (
    <div className="page-header">
      <p className="breadcrumb">
        <Link to="/">HOME</Link>
        <span> // </span>
        <span>{title}</span>
        <span className="official"> Official Page</span>
      </p>
      <h1>{title}</h1>
      <p className="page-desc">{description}</p>
    </div>
  );
}

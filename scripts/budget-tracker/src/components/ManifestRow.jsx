import { categories } from '../data/categories.js'

//Component displaying a single row of the manifest display/update table

function ManifestRow({
    component,
    onEdit,
    onDelete,
    onAdjustQuantity
}){
    //Destructure fields needed to display the row from the manifest component
    const {
        id,
        name,
        status,
        category,
        quantity,
        estUnitPriceCents,
        actUnitPriceCents,
        componentDocURL
    } = component;

    //Get the unit price in cents depending on status, and the total price from this
    const unitPriceCents = status === "planned"
    ? estUnitPriceCents
    : actUnitPriceCents;

    const totalPriceCents = unitPriceCents * quantity;

    //Get the categorical info for the component manifest row
    const categoryInfo = categories.find(component =>
        component.id === category
    )

    //Capitalize the first letter of the status for the display
    const statusDisplay = status.charAt(0).toUpperCase() + status.slice(1);

    return(
        <tr className="manifest-row">
            <td className="manifest-row-name">
                {name}
            </td>

            <td className="manifest-row-category">
                {categoryInfo?.label ?? category}
            </td>

            {/*Dynamically generate styling classname based on purchase status, planned/actual purchases
            will have different styling*/}
            <td className={`manifest-status manifest-status--${status}`}>
                {statusDisplay}
            </td>

            <td className="manifest-row-quantity">
                <div className="manifest-quantity-controls">
                    <button
                        type="button"
                        className="manifest-quantity-button"
                        onClick={() => onAdjustQuantity(id, -1)}
                        disabled={quantity <= 1}
                        aria-label="Decrease quantity"
                    >
                        −
                    </button>

                    <span className="manifest-quantity-value">
                        {quantity}
                    </span>

                    <button
                        type="button"
                        className="manifest-quantity-button"
                        onClick={() => onAdjustQuantity(id, 1)}
                        aria-label="Increase quantity"
                    >
                        +
                    </button>
                </div>
            </td>

            <td className = "manifest-row-unit-price">
                ${(unitPriceCents / 100).toFixed(2)}
            </td>

            <td className = "manifest-row-total-price">
                ${(totalPriceCents / 100).toFixed(2)}
            </td>
            
            {/* If available, manifest row docs will be hotlinked. Otherwise n/a entry here*/}
            <td className = "manifest-row-docs">
                {componentDocURL ? (
                    <a
                        href={componentDocURL}
                        target="_blank"
                        rel = "noopener noreferrer"
                    >
                        Docs
                    </a>
                ) : (
                    <span className="manifest-no-docs">N/A</span>
                )}
            </td>

            <td className = "action-buttons">
                <div className="action-buttons-container">
                    <button
                        type="button"
                        className = "edit-component-button"
                        onClick={() => onEdit(id)}
                        aria-label = "Edit Component">

                            Edit
                    </button>

                    <button
                        type="button"
                        className = "delete-component-button"
                        onClick={() => onDelete(id)}
                        aria-label = "Delete Component">

                            Delete
                    </button>

                </div>
            </td>
        </tr>
    )

}

export default ManifestRow
import ManifestRow from "./ManifestRow";
import "../styling/ManifestTable.css"

function ManifestTable({
    manifest,
    onEdit,
    onDelete,
    onAdjustQuantity
}){

    return(
        <table className="manifest-table">
            <thead>
                <tr>
                    <th>Name</th>
                    <th>Category</th>
                    <th>Status</th>
                    <th>Quantity</th>
                    <th>Unit Price</th>
                    <th>Total Price</th>
                    <th>Docs</th>
                    <th>Actions</th>
                </tr>
            </thead>

            <tbody>
                {manifest.map(component => (
                    <ManifestRow
                        key={component.id}
                        onAdjustQuantity={onAdjustQuantity}
                        component={component}
                        onEdit={onEdit}
                    />

                    
                ))}
            </tbody>
        </table>
    )

}

export default ManifestTable